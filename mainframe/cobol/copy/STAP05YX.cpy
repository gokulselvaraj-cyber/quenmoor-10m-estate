      * ==================================================================
      * COPYBOOK : STAP05YX - APAC1PROJECT STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAP05YX.
           05  STAP-REC-TYPE        PIC X(2).
           05  STAP-STATEMENT-NO          PIC X(12).
           05  STAP-PROJECT-REF           PIC X(10).
           05  STAP-APPROVED-FLAG         PIC X.
           05  STAP-SETTLEMENT-DATE       PIC 9(8).
           05  STAP-SETTLEMENT-DATE-R REDEFINES STAP-SETTLEMENT-DATE.
               10  STAP-YYYY  PIC 9(4).
               10  STAP-MM    PIC 99.
               10  STAP-DD    PIC 99.
           05  STAP-VESSEL-NAME           PIC X(40).
           05  STAP-BROKER-REF            PIC X(14).
           05  STAP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  STAP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  STAP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  STAP-CREATED-BY            PIC X(12).
           05  STAP-FILLER          PIC X(25).
