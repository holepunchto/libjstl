#include <assert.h>
#include <js.h>
#include <string>
#include <uv.h>
#include <optional>

#include <jstl/std.h>

std::optional<std::string>
on_string(js_env_t *, std::optional<std::string> value) {
  return value;
}

std::optional<int32_t>
on_number(js_env_t *, std::optional<int32_t> value) {
  return value;
}

static constexpr js_function_options_t checked = [] {
  js_function_options_t options;
  options.checked = true;
  return options;
}();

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

  js_handle_scope_t *scope;
  e = js_open_handle_scope(env, &scope);
  assert(e == 0);

  js_value_t *global;
  e = js_get_global(env, &global);
  assert(e == 0);

  e = js_set_property<on_string, checked>(env, global, "string");
  assert(e == 0);

  e = js_set_property<on_number, checked>(env, global, "number");
  assert(e == 0);

  assert(run(env, "string('abc') === 'abc'"));

  assert(run(env, "string(null) === null"));

  assert(run(env, "string(undefined) === null"));

  assert(run(env, "number(42) === 42"));

  assert(run(env, "number(undefined) === undefined"));

  assert(run(env, "try { number(null); false } catch (err) { err instanceof TypeError }"));

  e = js_close_handle_scope(env, scope);
  assert(e == 0);

  e = js_destroy_env(env);
  assert(e == 0);

  e = js_destroy_platform(platform);
  assert(e == 0);

  e = uv_run(loop, UV_RUN_DEFAULT);
  assert(e == 0);
}
