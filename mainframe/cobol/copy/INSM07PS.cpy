      * ==================================================================
      * COPYBOOK : INSM07PS - IBERIA1MARINE INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSM07PS.
           05  INSM-REC-TYPE        PIC X(2).
           05  INSM-INSTALMENT-NO         PIC X(12).
           05  INSM-MARINE-REF            PIC X(12).
           05  INSM-CREATED-BY            PIC X(12).
           05  INSM-APPROVED-FLAG         PIC X.
           05  INSM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSM-INSURED-NAME          PIC X(60).
           05  INSM-VOYAGE-REF            PIC X(16).
           05  INSM-REMARKS               PIC X(120).
           05  INSM-EXPIRY-DATE           PIC 9(8).
           05  INSM-EXPIRY-DATE-R REDEFINES INSM-EXPIRY-DATE.
               10  INSM-YYYY  PIC 9(4).
               10  INSM-MM    PIC 99.
               10  INSM-DD    PIC 99.
           05  INSM-FILLER          PIC X(32).
