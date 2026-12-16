      * ==================================================================
      * COPYBOOK : CANO059I - EMEA1OFFSHORE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANO059I.
           05  CANO-REC-TYPE        PIC X(2).
           05  CANO-CANCELLATION-NO       PIC X(12).
           05  CANO-OFFSHORE-REF          PIC X(16).
           05  CANO-PORT-OF-LOADING       PIC X(5).
           05  CANO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CANO-VOYAGE-REF            PIC X(16).
           05  CANO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CANO-CARGO-CLASS           PIC X(4).
           05  CANO-SURVEYOR-REF          PIC X(12).
           05  CANO-CURRENCY-CODE         PIC X(3).
           05  CANO-VESSEL-NAME           PIC X(40).
           05  CANO-CREATED-BY            PIC X(12).
           05  CANO-FILLER          PIC X(22).
