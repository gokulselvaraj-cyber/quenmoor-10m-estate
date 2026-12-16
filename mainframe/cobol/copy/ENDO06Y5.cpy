      * ==================================================================
      * COPYBOOK : ENDO06Y5 - NORDIC1OFFSHORE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDO06Y5.
           05  ENDO-REC-TYPE        PIC X(2).
           05  ENDO-ENDORSEMENT-NO        PIC X(12).
           05  ENDO-OFFSHORE-REF          PIC X(12).
           05  ENDO-CREATED-TS            PIC X(26).
           05  ENDO-APPROVED-FLAG         PIC X.
           05  ENDO-CONTACT-EMAIL         PIC X(80).
           05  ENDO-SURVEYOR-REF          PIC X(12).
           05  ENDO-VOYAGE-REF            PIC X(16).
           05  ENDO-SETTLEMENT-DATE       PIC 9(8).
           05  ENDO-SETTLEMENT-DATE-R REDEFINES ENDO-SETTLEMENT-DATE.
               10  ENDO-YYYY  PIC 9(4).
               10  ENDO-MM    PIC 99.
               10  ENDO-DD    PIC 99.
           05  ENDO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ENDO-FILLER          PIC X(21).
