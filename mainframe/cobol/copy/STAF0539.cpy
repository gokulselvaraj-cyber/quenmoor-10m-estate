      * ==================================================================
      * COPYBOOK : STAF0539 - EMEA1FLEET STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAF0539.
           05  STAF-REC-TYPE        PIC X(2).
           05  STAF-STATEMENT-NO          PIC X(12).
           05  STAF-FLEET-REF             PIC X(12).
           05  STAF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  STAF-COUNTRY-CODE          PIC X(2).
           05  STAF-SURVEYOR-REF          PIC X(12).
           05  STAF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  STAF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  STAF-LIEN-FLAG             PIC X.
           05  STAF-LINE-COUNT            PIC S9(9) COMP.
           05  STAF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  STAF-EXPIRY-DATE           PIC 9(8).
           05  STAF-EXPIRY-DATE-R REDEFINES STAF-EXPIRY-DATE.
               10  STAF-YYYY  PIC 9(4).
               10  STAF-MM    PIC 99.
               10  STAF-DD    PIC 99.
           05  STAF-FILLER          PIC X(37).
