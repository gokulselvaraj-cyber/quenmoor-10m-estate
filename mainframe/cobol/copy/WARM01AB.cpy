      * ==================================================================
      * COPYBOOK : WARM01AB - APAC MARINE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARM01AB.
           05  WARM-REC-TYPE        PIC X(2).
           05  WARM-WARRANTY-NO           PIC X(12).
           05  WARM-MARINE-REF            PIC X(12).
           05  WARM-SURVEYOR-REF          PIC X(12).
           05  WARM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  WARM-CARGO-CLASS           PIC X(4).
           05  WARM-QUANTITY              PIC S9(9) COMP.
           05  WARM-INSURED-NAME          PIC X(60).
           05  WARM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  WARM-APPROVED-FLAG         PIC X.
           05  WARM-VOYAGE-REF            PIC X(16).
           05  WARM-PORT-OF-LOADING       PIC X(5).
           05  WARM-FILLER          PIC X(27).
