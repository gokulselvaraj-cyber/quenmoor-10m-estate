      * ==================================================================
      * COPYBOOK : RETM07JK - IBERIA1MARINE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETM07JK.
           05  RETM-REC-TYPE        PIC X(2).
           05  RETM-RETROCESSION-NO       PIC X(12).
           05  RETM-MARINE-REF            PIC X(16).
           05  RETM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RETM-CANCELLED-FLAG        PIC X.
           05  RETM-CREATED-TS            PIC X(26).
           05  RETM-PRIORITY              PIC S9(9) COMP.
           05  RETM-EXPIRY-DATE           PIC 9(8).
           05  RETM-EXPIRY-DATE-R REDEFINES RETM-EXPIRY-DATE.
               10  RETM-YYYY  PIC 9(4).
               10  RETM-MM    PIC 99.
               10  RETM-DD    PIC 99.
           05  RETM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RETM-CREATED-BY            PIC X(12).
           05  RETM-COUNTRY-CODE          PIC X(2).
           05  RETM-FILLER          PIC X(24).
