      * ==================================================================
      * COPYBOOK : COMT05M6 - APAC1TRANSIT COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMT05M6.
           05  COMT-REC-TYPE        PIC X(2).
           05  COMT-COMMISSION-NO         PIC X(12).
           05  COMT-TRANSIT-REF           PIC X(12).
           05  COMT-UPDATED-TS            PIC X(26).
           05  COMT-TREATY-REF            PIC X(12).
           05  COMT-CANCELLED-FLAG        PIC X.
           05  COMT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMT-VOYAGE-REF            PIC X(16).
           05  COMT-CREATED-TS            PIC X(26).
           05  COMT-STATUS-CODE           PIC X(3).
           05  COMT-FILLER          PIC X(22).
