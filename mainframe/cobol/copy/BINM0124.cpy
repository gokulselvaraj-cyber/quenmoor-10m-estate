      * ==================================================================
      * COPYBOOK : BINM0124 - EMEA MARINE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINM0124.
           05  BINM-REC-TYPE        PIC X(2).
           05  BINM-BINDER-NO             PIC X(12).
           05  BINM-MARINE-REF            PIC X(12).
           05  BINM-BROKER-REF            PIC X(14).
           05  BINM-UPDATED-TS            PIC X(26).
           05  BINM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BINM-EFFECTIVE-DATE        PIC 9(8).
           05  BINM-EFFECTIVE-DATE-R REDEFINES BINM-EFFECTIVE-DATE.
               10  BINM-YYYY  PIC 9(4).
               10  BINM-MM    PIC 99.
               10  BINM-DD    PIC 99.
           05  BINM-VESSEL-NAME           PIC X(40).
           05  BINM-PRIORITY              PIC S9(9) COMP.
           05  BINM-SETTLEMENT-DATE       PIC 9(8).
           05  BINM-SETTLEMENT-DATE-R REDEFINES BINM-SETTLEMENT-DATE.
               10  BINM-YYYY  PIC 9(4).
               10  BINM-MM    PIC 99.
               10  BINM-DD    PIC 99.
           05  BINM-PERIL-CODE            PIC X(4).
           05  BINM-CANCELLED-FLAG        PIC X.
           05  BINM-EXPIRY-DATE           PIC 9(8).
           05  BINM-EXPIRY-DATE-R REDEFINES BINM-EXPIRY-DATE.
               10  BINM-YYYY  PIC 9(4).
               10  BINM-MM    PIC 99.
               10  BINM-DD    PIC 99.
           05  BINM-PORT-OF-DISCHARGE     PIC X(5).
           05  BINM-CREATED-TS            PIC X(26).
           05  BINM-FILLER          PIC X(20).
