#!/usr/bin/env bash
# index.html 을 고친 뒤 실행하면 학생용·교사용 페이지를 똑같이 맞춰요
# (두 파일은 내용이 같고, 파일 이름에 teacher 가 들어 있으면 교사용으로 열려요)
cd "$(dirname "$0")/../server/public"
cp index.html student.html
cp index.html teacher.html
echo "student.html, teacher.html 을 index.html 과 같게 맞췄어요"
