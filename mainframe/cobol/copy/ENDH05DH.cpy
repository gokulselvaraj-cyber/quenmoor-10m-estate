      * ==================================================================
      * COPYBOOK : ENDH05DH - EMEA1HULL ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDH05DH.
           05  ENDH-REC-TYPE        PIC X(2).
           05  ENDH-ENDORSEMENT-NO        PIC X(12).
           05  ENDH-HULL-REF              PIC X(10).
           05  ENDH-CANCELLED-FLAG        PIC X.
           05  ENDH-CREATED-BY            PIC X(12).
           05  ENDH-REMARKS               PIC X(120).
           05  ENDH-PORT-OF-LOADING       PIC X(5).
           05  ENDH-UPDATED-TS            PIC X(26).
           05  ENDH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDH-PRIORITY              PIC S9(9) COMP.
           05  ENDH-TREATY-REF            PIC X(12).
           05  ENDH-SETTLEMENT-DATE       PIC 9(8).
           05  ENDH-SETTLEMENT-DATE-R REDEFINES ENDH-SETTLEMENT-DATE.
               10  ENDH-YYYY  PIC 9(4).
               10  ENDH-MM    PIC 99.
               10  ENDH-DD    PIC 99.
           05  ENDH-CURRENCY-CODE         PIC X(3).
           05  ENDH-PERIL-CODE            PIC X(4).
           05  ENDH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ENDH-FILLER          PIC X(21).
