      * ==================================================================
      * COPYBOOK : DOCM07C0 - IBERIA1MARINE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCM07C0.
           05  DOCM-REC-TYPE        PIC X(2).
           05  DOCM-DOCUMENT-NO           PIC X(12).
           05  DOCM-MARINE-REF            PIC X(12).
           05  DOCM-EFFECTIVE-DATE        PIC 9(8).
           05  DOCM-EFFECTIVE-DATE-R REDEFINES DOCM-EFFECTIVE-DATE.
               10  DOCM-YYYY  PIC 9(4).
               10  DOCM-MM    PIC 99.
               10  DOCM-DD    PIC 99.
           05  DOCM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCM-LINE-COUNT            PIC S9(9) COMP.
           05  DOCM-STATUS-CODE           PIC X(3).
           05  DOCM-EXPIRY-DATE           PIC 9(8).
           05  DOCM-EXPIRY-DATE-R REDEFINES DOCM-EXPIRY-DATE.
               10  DOCM-YYYY  PIC 9(4).
               10  DOCM-MM    PIC 99.
               10  DOCM-DD    PIC 99.
           05  DOCM-SETTLEMENT-DATE       PIC 9(8).
           05  DOCM-SETTLEMENT-DATE-R REDEFINES DOCM-SETTLEMENT-DATE.
               10  DOCM-YYYY  PIC 9(4).
               10  DOCM-MM    PIC 99.
               10  DOCM-DD    PIC 99.
           05  DOCM-SURVEYOR-REF          PIC X(12).
           05  DOCM-PRIORITY              PIC S9(9) COMP.
           05  DOCM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCM-CREATED-TS            PIC X(26).
           05  DOCM-UPDATED-TS            PIC X(26).
           05  DOCM-FILLER          PIC X(16).
