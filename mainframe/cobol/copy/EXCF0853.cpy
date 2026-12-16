      * ==================================================================
      * COPYBOOK : EXCF0853 - GULF1FLEET EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCF0853.
           05  EXCF-REC-TYPE        PIC X(2).
           05  EXCF-EXCESS-NO             PIC X(12).
           05  EXCF-FLEET-REF             PIC X(10).
           05  EXCF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCF-CARGO-CLASS           PIC X(4).
           05  EXCF-CONTACT-EMAIL         PIC X(80).
           05  EXCF-VESSEL-NAME           PIC X(40).
           05  EXCF-SETTLEMENT-DATE       PIC 9(8).
           05  EXCF-SETTLEMENT-DATE-R REDEFINES EXCF-SETTLEMENT-DATE.
               10  EXCF-YYYY  PIC 9(4).
               10  EXCF-MM    PIC 99.
               10  EXCF-DD    PIC 99.
           05  EXCF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCF-SURVEYOR-REF          PIC X(12).
           05  EXCF-VOYAGE-REF            PIC X(16).
           05  EXCF-CREATED-BY            PIC X(12).
           05  EXCF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCF-FILLER          PIC X(31).
