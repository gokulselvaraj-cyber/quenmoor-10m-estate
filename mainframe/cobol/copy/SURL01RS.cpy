      * ==================================================================
      * COPYBOOK : SURL01RS - AMER LIABILITY SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURL01RS.
           05  SURL-REC-TYPE        PIC X(2).
           05  SURL-SURVEYOR-NO           PIC X(12).
           05  SURL-LIABILITY-REF         PIC X(12).
           05  SURL-REMARKS               PIC X(120).
           05  SURL-CURRENCY-CODE         PIC X(3).
           05  SURL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURL-CREATED-BY            PIC X(12).
           05  SURL-LINE-COUNT            PIC S9(9) COMP.
           05  SURL-PERIL-CODE            PIC X(4).
           05  SURL-VOYAGE-REF            PIC X(16).
           05  SURL-UPDATED-TS            PIC X(26).
           05  SURL-FILLER          PIC X(32).
