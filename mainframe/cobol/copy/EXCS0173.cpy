      * ==================================================================
      * COPYBOOK : EXCS0173 - APAC STORAGE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCS0173.
           05  EXCS-REC-TYPE        PIC X(2).
           05  EXCS-EXCESS-NO             PIC X(12).
           05  EXCS-STORAGE-REF           PIC X(10).
           05  EXCS-PERIL-CODE            PIC X(4).
           05  EXCS-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCS-CANCELLED-FLAG        PIC X.
           05  EXCS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCS-INSURED-NAME          PIC X(60).
           05  EXCS-CREATED-TS            PIC X(26).
           05  EXCS-STATUS-CODE           PIC X(3).
           05  EXCS-FILLER          PIC X(31).
