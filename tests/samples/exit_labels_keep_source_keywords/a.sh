f() {
  if [ -z "$1" ]; then
    return 1
  fi
  exit 2
}
