      * ==================================================================
      * COPYBOOK : CURI00KR - EMEA INLAND CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURI00KR.
           05  CURI-REC-TYPE        PIC X(2).
           05  CURI-CURRENCY-NO           PIC X(12).
           05  CURI-INLAND-REF            PIC X(12).
           05  CURI-CREATED-TS            PIC X(26).
           05  CURI-UPDATED-TS            PIC X(26).
           05  CURI-CANCELLED-FLAG        PIC X.
           05  CURI-STATUS-CODE           PIC X(3).
           05  CURI-TREATY-REF            PIC X(12).
           05  CURI-BROKER-REF            PIC X(14).
           05  CURI-PORT-OF-LOADING       PIC X(5).
           05  CURI-FILLER          PIC X(19).
