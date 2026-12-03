#include <assert.h>
#include <js.h>
#include <uv.h>

#include <jstl.h>

static js_value_t *
on_add(js_env_t *env, js_callback_info_t *info) {
  int e;

  size_t argc = 2;
  js_value_t *argv[2];

  e = js_get_callback_info(env, info, &argc, argv, NULL, NULL);
  assert(e == 0);

  int32_t a, b;
  e = js_get_value_int32(env, argv[0], &a);
  assert(e == 0);

  e = js_get_value_int32(env, argv[1], &b);
  assert(e == 0);

  js_value_t *result;
  e = js_create_int32(env, a + b, &result);
  assert(e == 0);

  return result;
}

static js_value_t *
on_count(js_env_t *env, js_callback_info_t *info) {
  int e;

  void *data;
  e = js_get_callback_info(env, info, NULL, NULL, NULL, &data);
  assert(e == 0);

  (*static_cast<int32_t *>(data))++;

  return NULL;
}

static bool
run(js_env_t *env, const char *script) {
  int e;

  js_value_t *source;
  e = js_create_string_utf8(env, reinterpret_cast<const utf8_t *>(script), size_t(-1), &source);
  assert(e == 0);

  js_value_t *result;
  e = js_run_script(env, NULL, 0, 0, source, &result);
  assert(e == 0);

  bool value;
  e = js_get_value_bool(env, result, &value);
  assert(e == 0);

  return value;
}

int
main() {
  int e;

  uv_loop_t *loop = uv_default_loop();

  js_platform_t *platform;
  e = js_create_platform(loop, NULL, &platform);
  assert(e == 0);

  js_env_t *env;
  e = js_create_env(loop, platform, NULL, &env);
  assert(e == 0);

  {
    js_scope_t scope(env);

    js_object_t global;
    e = js_get_global(env, global);
    assert(e == 0);

    js_object_t add;
    e = js_create_function<on_add>(env, "add", add);
    assert(e == 0);

    e = js_set_property(env, global, "add", add);
    assert(e == 0);

    int32_t calls = 0;

    e = js_set_property<on_count>(env, global, "count", &calls);
    assert(e == 0);

    assert(run(env, "add.name === 'add' && add(1, 2) === 3"));

    assert(run(env, "count(); count(); true"));

    assert(calls == 2);
  }

  e = js_destroy_env(env);
  assert(e == 0);

  e = js_destroy_platform(platform);
  assert(e == 0);

  e = uv_run(loop, UV_RUN_DEFAULT);
  assert(e == 0);
}
