      * ==================================================================
      * COPYBOOK : RETL04Y8 - LEVANT LIABILITY RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETL04Y8.
           05  RETL-REC-TYPE        PIC X(2).
           05  RETL-RETROCESSION-NO       PIC X(12).
           05  RETL-LIABILITY-REF         PIC X(16).
           05  RETL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RETL-CARGO-CLASS           PIC X(4).
           05  RETL-SETTLEMENT-DATE       PIC 9(8).
           05  RETL-SETTLEMENT-DATE-R REDEFINES RETL-SETTLEMENT-DATE.
               10  RETL-YYYY  PIC 9(4).
               10  RETL-MM    PIC 99.
               10  RETL-DD    PIC 99.
           05  RETL-REMARKS               PIC X(120).
           05  RETL-PORT-OF-LOADING       PIC X(5).
           05  RETL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RETL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RETL-APPROVED-FLAG         PIC X.
           05  RETL-TREATY-REF            PIC X(12).
           05  RETL-FILLER          PIC X(24).
