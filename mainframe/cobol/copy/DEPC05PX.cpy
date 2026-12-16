      * ==================================================================
      * COPYBOOK : DEPC05PX - APAC1CARGO DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPC05PX.
           05  DEPC-REC-TYPE        PIC X(2).
           05  DEPC-DEPOT-NO              PIC X(12).
           05  DEPC-CARGO-REF             PIC X(12).
           05  DEPC-BROKER-REF            PIC X(14).
           05  DEPC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPC-COUNTRY-CODE          PIC X(2).
           05  DEPC-PORT-OF-LOADING       PIC X(5).
           05  DEPC-TREATY-REF            PIC X(12).
           05  DEPC-SETTLEMENT-DATE       PIC 9(8).
           05  DEPC-SETTLEMENT-DATE-R REDEFINES DEPC-SETTLEMENT-DATE.
               10  DEPC-YYYY  PIC 9(4).
               10  DEPC-MM    PIC 99.
               10  DEPC-DD    PIC 99.
           05  DEPC-CANCELLED-FLAG        PIC X.
           05  DEPC-FILLER          PIC X(37).
