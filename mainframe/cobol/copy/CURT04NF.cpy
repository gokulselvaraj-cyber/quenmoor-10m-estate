      * ==================================================================
      * COPYBOOK : CURT04NF - LEVANT TRANSIT CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURT04NF.
           05  CURT-REC-TYPE        PIC X(2).
           05  CURT-CURRENCY-NO           PIC X(12).
           05  CURT-TRANSIT-REF           PIC X(16).
           05  CURT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CURT-SURVEYOR-REF          PIC X(12).
           05  CURT-BROKER-REF            PIC X(14).
           05  CURT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CURT-STATUS-CODE           PIC X(3).
           05  CURT-PORT-OF-LOADING       PIC X(5).
           05  CURT-CARGO-CLASS           PIC X(4).
           05  CURT-PORT-OF-DISCHARGE     PIC X(5).
           05  CURT-VOYAGE-REF            PIC X(16).
           05  CURT-SETTLEMENT-DATE       PIC 9(8).
           05  CURT-SETTLEMENT-DATE-R REDEFINES CURT-SETTLEMENT-DATE.
               10  CURT-YYYY  PIC 9(4).
               10  CURT-MM    PIC 99.
               10  CURT-DD    PIC 99.
           05  CURT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CURT-TREATY-REF            PIC X(12).
           05  CURT-FILLER          PIC X(19).
