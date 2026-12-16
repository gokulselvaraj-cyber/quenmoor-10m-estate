      * ==================================================================
      * COPYBOOK : COMF07F6 - IBERIA1FLEET COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMF07F6.
           05  COMF-REC-TYPE        PIC X(2).
           05  COMF-COMMISSION-NO         PIC X(12).
           05  COMF-FLEET-REF             PIC X(12).
           05  COMF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COMF-SETTLEMENT-DATE       PIC 9(8).
           05  COMF-SETTLEMENT-DATE-R REDEFINES COMF-SETTLEMENT-DATE.
               10  COMF-YYYY  PIC 9(4).
               10  COMF-MM    PIC 99.
               10  COMF-DD    PIC 99.
           05  COMF-STATUS-CODE           PIC X(3).
           05  COMF-SURVEYOR-REF          PIC X(12).
           05  COMF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COMF-LIEN-FLAG             PIC X.
           05  COMF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COMF-CREATED-TS            PIC X(26).
           05  COMF-CANCELLED-FLAG        PIC X.
           05  COMF-COUNTRY-CODE          PIC X(2).
           05  COMF-LINE-COUNT            PIC S9(9) COMP.
           05  COMF-FILLER          PIC X(34).
