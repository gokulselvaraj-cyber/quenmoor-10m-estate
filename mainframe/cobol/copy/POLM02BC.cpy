      * ==================================================================
      * COPYBOOK : POLM02BC - NORDIC MARINE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLM02BC.
           05  POLM-REC-TYPE        PIC X(2).
           05  POLM-POLICY-NO             PIC X(12).
           05  POLM-MARINE-REF            PIC X(12).
           05  POLM-INSURED-NAME          PIC X(60).
           05  POLM-VESSEL-NAME           PIC X(40).
           05  POLM-REMARKS               PIC X(120).
           05  POLM-PORT-OF-LOADING       PIC X(5).
           05  POLM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  POLM-SETTLEMENT-DATE       PIC 9(8).
           05  POLM-SETTLEMENT-DATE-R REDEFINES POLM-SETTLEMENT-DATE.
               10  POLM-YYYY  PIC 9(4).
               10  POLM-MM    PIC 99.
               10  POLM-DD    PIC 99.
           05  POLM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  POLM-CARGO-CLASS           PIC X(4).
           05  POLM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLM-FILLER          PIC X(16).
