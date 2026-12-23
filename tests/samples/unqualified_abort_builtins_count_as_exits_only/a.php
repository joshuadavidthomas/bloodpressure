<?php
function bare() {
  die("a");
  exit(1);
}
function qualified() {
  Foo::exit();
  \Foo\die();
}
