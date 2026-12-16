      * ==================================================================
      * COPYBOOK : SHIC03FM - GULF CARGO SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIC03FM.
           05  SHIC-REC-TYPE        PIC X(2).
           05  SHIC-SHIPMENT-NO           PIC X(12).
           05  SHIC-CARGO-REF             PIC X(12).
           05  SHIC-INSURED-NAME          PIC X(60).
           05  SHIC-PERIL-CODE            PIC X(4).
           05  SHIC-EFFECTIVE-DATE        PIC 9(8).
           05  SHIC-EFFECTIVE-DATE-R REDEFINES SHIC-EFFECTIVE-DATE.
               10  SHIC-YYYY  PIC 9(4).
               10  SHIC-MM    PIC 99.
               10  SHIC-DD    PIC 99.
           05  SHIC-CREATED-TS            PIC X(26).
           05  SHIC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SHIC-CANCELLED-FLAG        PIC X.
           05  SHIC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SHIC-FILLER          PIC X(26).
