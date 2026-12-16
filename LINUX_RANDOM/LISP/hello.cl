(defparameter *name* "G_ETER")


(defun hello-world ()
    (format t "Hello, World!"))

(defun double-world ()
    (hello-world)
    (hello-world)
    (hello-world))

(setq items '())

(defun hello (&optional name)
  "Say hello."
  (format t "Hello ~a!" (or name *name*)))



