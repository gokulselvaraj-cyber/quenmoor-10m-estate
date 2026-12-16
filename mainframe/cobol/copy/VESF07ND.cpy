      * ==================================================================
      * COPYBOOK : VESF07ND - IBERIA1FLEET VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESF07ND.
           05  VESF-REC-TYPE        PIC X(2).
           05  VESF-VESSEL-NO             PIC X(12).
           05  VESF-FLEET-REF             PIC X(10).
           05  VESF-LIEN-FLAG             PIC X.
           05  VESF-CREATED-BY            PIC X(12).
           05  VESF-LINE-COUNT            PIC S9(9) COMP.
           05  VESF-SETTLEMENT-DATE       PIC 9(8).
           05  VESF-SETTLEMENT-DATE-R REDEFINES VESF-SETTLEMENT-DATE.
               10  VESF-YYYY  PIC 9(4).
               10  VESF-MM    PIC 99.
               10  VESF-DD    PIC 99.
           05  VESF-TREATY-REF            PIC X(12).
           05  VESF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VESF-SURVEYOR-REF          PIC X(12).
           05  VESF-FILLER          PIC X(17).
