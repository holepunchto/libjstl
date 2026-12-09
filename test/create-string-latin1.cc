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

  const latin1_t latin1[] = {'c', 'a', 'f', 0xe9};

  js_string_t string;
  e = js_create_string_latin1(env, latin1, sizeof(latin1), string);
  assert(e == 0);

  utf8_t utf8[8];
  size_t len;
  e = js_get_value_string_utf8(env, static_cast<js_value_t *>(string), utf8, sizeof(utf8), &len);
  assert(e == 0);

  assert(len == 5);
  assert(memcmp(utf8, "caf\xc3\xa9", 5) == 0);

  e = js_close_handle_scope(env, scope);
  assert(e == 0);

  e = js_destroy_env(env);
  assert(e == 0);

  e = js_destroy_platform(platform);
  assert(e == 0);

  e = uv_run(loop, UV_RUN_DEFAULT);
  assert(e == 0);
}
