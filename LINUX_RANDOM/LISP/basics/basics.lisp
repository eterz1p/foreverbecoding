(defun lesp-abs (num)
  (if (>= num 0)
      num
      (- num)))

(defun lesp-print-list (list)
  (format t "~a~%" list))
 
(defun lesp-sum-list (list)
  (if (<= (length list) 0)
      0
      (+ (car list) (lesp-sum-list (cdr list)))))

(defun lesp-square (num)
  (* num num))

(defun lesp-sqr-list (list)
  (if (<= (length list) 0)
      nil
      (cons (lesp-square (car list)) (lesp-sqr-list (cdr list)))))

(defun lesp-test (condition num)
  (if condition
      nil
      num))


(defun lesp-remove-if (condition list)
  (if (<= (length list) 0)
      nil
      (cons (lesp-test ))

;; Recommended next step
;; Write a function that filters a list based on a condition (e.g., keep even numbers).
;; It’s a natural next step after summing and squaring
;; Uses recursion, car/cdr, if, and cons
;; Teaches how to selectively build a new list
