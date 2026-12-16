      * ==================================================================
      * COPYBOOK : SURL07VS - GULF1LIABILITY SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURL07VS.
           05  SURL-REC-TYPE        PIC X(2).
           05  SURL-SURVEYOR-NO           PIC X(12).
           05  SURL-LIABILITY-REF         PIC X(10).
           05  SURL-UPDATED-TS            PIC X(26).
           05  SURL-LINE-COUNT            PIC S9(9) COMP.
           05  SURL-PORT-OF-LOADING       PIC X(5).
           05  SURL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURL-PORT-OF-DISCHARGE     PIC X(5).
           05  SURL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SURL-COUNTRY-CODE          PIC X(2).
           05  SURL-QUANTITY              PIC S9(9) COMP.
           05  SURL-FILLER          PIC X(32).
