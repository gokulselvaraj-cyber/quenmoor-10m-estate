      * ==================================================================
      * COPYBOOK : EXCB03QP - GULF BROKER EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCB03QP.
           05  EXCB-REC-TYPE        PIC X(2).
           05  EXCB-EXCLUSION-NO          PIC X(12).
           05  EXCB-BROKER-REF            PIC X(10).
           05  EXCB-PERIL-CODE            PIC X(4).
           05  EXCB-EXPIRY-DATE           PIC 9(8).
           05  EXCB-EXPIRY-DATE-R REDEFINES EXCB-EXPIRY-DATE.
               10  EXCB-YYYY  PIC 9(4).
               10  EXCB-MM    PIC 99.
               10  EXCB-DD    PIC 99.
           05  EXCB-INSURED-NAME          PIC X(60).
           05  EXCB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCB-CREATED-TS            PIC X(26).
           05  EXCB-QUANTITY              PIC S9(9) COMP.
           05  EXCB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCB-LINE-COUNT            PIC S9(9) COMP.
           05  EXCB-FILLER          PIC X(17).
