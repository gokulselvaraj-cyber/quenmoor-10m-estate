      * ==================================================================
      * COPYBOOK : ADJT059E - EMEA1TRANSIT ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJT059E.
           05  ADJT-REC-TYPE        PIC X(2).
           05  ADJT-ADJUSTER-NO           PIC X(12).
           05  ADJT-TRANSIT-REF           PIC X(16).
           05  ADJT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ADJT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ADJT-SURVEYOR-REF          PIC X(12).
           05  ADJT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ADJT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ADJT-CARGO-CLASS           PIC X(4).
           05  ADJT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ADJT-CREATED-BY            PIC X(12).
           05  ADJT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJT-APPROVED-FLAG         PIC X.
           05  ADJT-PORT-OF-LOADING       PIC X(5).
           05  ADJT-FILLER          PIC X(18).
