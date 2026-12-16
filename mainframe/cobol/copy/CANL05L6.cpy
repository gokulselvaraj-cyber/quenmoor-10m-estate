      * ==================================================================
      * COPYBOOK : CANL05L6 - APAC1LIABILITY CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANL05L6.
           05  CANL-REC-TYPE        PIC X(2).
           05  CANL-CANCELLATION-NO       PIC X(12).
           05  CANL-LIABILITY-REF         PIC X(16).
           05  CANL-PERIL-CODE            PIC X(4).
           05  CANL-CANCELLED-FLAG        PIC X.
           05  CANL-SURVEYOR-REF          PIC X(12).
           05  CANL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CANL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CANL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANL-CARGO-CLASS           PIC X(4).
           05  CANL-QUANTITY              PIC S9(9) COMP.
           05  CANL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANL-CURRENCY-CODE         PIC X(3).
           05  CANL-LINE-COUNT            PIC S9(9) COMP.
           05  CANL-VOYAGE-REF            PIC X(16).
           05  CANL-FILLER          PIC X(34).
