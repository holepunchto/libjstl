#include <assert.h>
#include <js.h>
#include <string.h>
#include <uv.h>

#include <jstl.h>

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

  js_string_t string;
  e = js_create_string(env, "caf\xc3\xa9", string);
  assert(e == 0);

  size_t len;
  e = js_get_value_string_latin1(env, string, nullptr, 0, len);
  assert(e == 0);

  assert(len == 4);

  latin1_t latin1[4];
  e = js_get_value_string_latin1(env, string, latin1, len, len);
  assert(e == 0);

  assert(len == 4);
  assert(memcmp(latin1, "caf\xe9", 4) == 0);

  e = js_close_handle_scope(env, scope);
  assert(e == 0);

  e = js_destroy_env(env);
  assert(e == 0);

  e = js_destroy_platform(platform);
  assert(e == 0);

  e = uv_run(loop, UV_RUN_DEFAULT);
  assert(e == 0);
}
