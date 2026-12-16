      * ==================================================================
      * COPYBOOK : ACCB02RM - NORDIC BROKER ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCB02RM.
           05  ACCB-REC-TYPE        PIC X(2).
           05  ACCB-ACCUMULATION-NO       PIC X(12).
           05  ACCB-BROKER-REF            PIC X(12).
           05  ACCB-CREATED-BY            PIC X(12).
           05  ACCB-LINE-COUNT            PIC S9(9) COMP.
           05  ACCB-CANCELLED-FLAG        PIC X.
           05  ACCB-COUNTRY-CODE          PIC X(2).
           05  ACCB-CREATED-TS            PIC X(26).
           05  ACCB-APPROVED-FLAG         PIC X.
           05  ACCB-CARGO-CLASS           PIC X(4).
           05  ACCB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCB-VESSEL-NAME           PIC X(40).
           05  ACCB-FILLER          PIC X(26).
