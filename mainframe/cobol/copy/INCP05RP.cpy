      * ==================================================================
      * COPYBOOK : INCP05RP - APAC1PROJECT INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCP05RP.
           05  INCP-REC-TYPE        PIC X(2).
           05  INCP-INCIDENT-NO           PIC X(12).
           05  INCP-PROJECT-REF           PIC X(16).
           05  INCP-LIEN-FLAG             PIC X.
           05  INCP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCP-UPDATED-TS            PIC X(26).
           05  INCP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INCP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCP-QUANTITY              PIC S9(9) COMP.
           05  INCP-INSURED-NAME          PIC X(60).
           05  INCP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INCP-CONTACT-EMAIL         PIC X(80).
           05  INCP-SETTLEMENT-DATE       PIC 9(8).
           05  INCP-SETTLEMENT-DATE-R REDEFINES INCP-SETTLEMENT-DATE.
               10  INCP-YYYY  PIC 9(4).
               10  INCP-MM    PIC 99.
               10  INCP-DD    PIC 99.
           05  INCP-FILLER          PIC X(29).
