      * ==================================================================
      * COPYBOOK : EXCS05N3 - APAC1STORAGE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCS05N3.
           05  EXCS-REC-TYPE        PIC X(2).
           05  EXCS-EXCESS-NO             PIC X(12).
           05  EXCS-STORAGE-REF           PIC X(10).
           05  EXCS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCS-REMARKS               PIC X(120).
           05  EXCS-INSURED-NAME          PIC X(60).
           05  EXCS-QUANTITY              PIC S9(9) COMP.
           05  EXCS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCS-SETTLEMENT-DATE       PIC 9(8).
           05  EXCS-SETTLEMENT-DATE-R REDEFINES EXCS-SETTLEMENT-DATE.
               10  EXCS-YYYY  PIC 9(4).
               10  EXCS-MM    PIC 99.
               10  EXCS-DD    PIC 99.
           05  EXCS-CREATED-TS            PIC X(26).
           05  EXCS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCS-LIEN-FLAG             PIC X.
           05  EXCS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCS-FILLER          PIC X(31).
