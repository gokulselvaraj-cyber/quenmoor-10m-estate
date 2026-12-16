      * ==================================================================
      * COPYBOOK : INCS07E1 - IBERIA1STORAGE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCS07E1.
           05  INCS-REC-TYPE        PIC X(2).
           05  INCS-INCIDENT-NO           PIC X(12).
           05  INCS-STORAGE-REF           PIC X(12).
           05  INCS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INCS-SETTLEMENT-DATE       PIC 9(8).
           05  INCS-SETTLEMENT-DATE-R REDEFINES INCS-SETTLEMENT-DATE.
               10  INCS-YYYY  PIC 9(4).
               10  INCS-MM    PIC 99.
               10  INCS-DD    PIC 99.
           05  INCS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCS-CREATED-TS            PIC X(26).
           05  INCS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INCS-LIEN-FLAG             PIC X.
           05  INCS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCS-UPDATED-TS            PIC X(26).
           05  INCS-FILLER          PIC X(17).
