#include <assert.h>
#include <js.h>
#include <uv.h>

#include <jstl.h>

static js_object_t
create(js_env_t *env) {
  int e;

  js_escapable_scope_t scope(env);

  js_object_t object;
  e = js_create_object(env, object);
  assert(e == 0);

  e = js_set_property(env, object, "value", int32_t(42));
  assert(e == 0);

  js_object_t escaped;
  e = js_escape_handle(env, scope, object, escaped);
  assert(e == 0);

  return escaped;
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

    js_object_t object = create(env);

    int32_t value;
    e = js_get_property(env, object, "value", value);
    assert(e == 0);

    assert(value == 42);
  }

  e = js_destroy_env(env);
  assert(e == 0);

  e = js_destroy_platform(platform);
  assert(e == 0);

  e = uv_run(loop, UV_RUN_DEFAULT);
  assert(e == 0);
}
