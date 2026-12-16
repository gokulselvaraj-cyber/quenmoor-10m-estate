      * ==================================================================
      * COPYBOOK : RETC00S8 - EMEA CARGO RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETC00S8.
           05  RETC-REC-TYPE        PIC X(2).
           05  RETC-RETROCESSION-NO       PIC X(12).
           05  RETC-CARGO-REF             PIC X(10).
           05  RETC-QUANTITY              PIC S9(9) COMP.
           05  RETC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RETC-APPROVED-FLAG         PIC X.
           05  RETC-CANCELLED-FLAG        PIC X.
           05  RETC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RETC-REMARKS               PIC X(120).
           05  RETC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RETC-BROKER-REF            PIC X(14).
           05  RETC-FILLER          PIC X(24).
