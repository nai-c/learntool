#pragma once

const int MAX_LENGTH = 1024 * 2;
const int HEAD_TOTAL_LEN = 4;
const int HEAD_ID_LEN = 2;
const int HEAD_DATA_LEN = 2;
const int MAX_RECVQUE = 10000;
const int MAX_SENDQUE = 10000;

enum MSG_IDS
{
    MSG_HELLO_WORD = 1001
};