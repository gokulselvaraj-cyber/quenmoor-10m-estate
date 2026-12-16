      * ==================================================================
      * COPYBOOK : BINF02JG - NORDIC FLEET BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINF02JG.
           05  BINF-REC-TYPE        PIC X(2).
           05  BINF-BINDER-NO             PIC X(12).
           05  BINF-FLEET-REF             PIC X(12).
           05  BINF-CARGO-CLASS           PIC X(4).
           05  BINF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINF-PORT-OF-DISCHARGE     PIC X(5).
           05  BINF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BINF-STATUS-CODE           PIC X(3).
           05  BINF-CANCELLED-FLAG        PIC X.
           05  BINF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BINF-LIEN-FLAG             PIC X.
           05  BINF-INSURED-NAME          PIC X(60).
           05  BINF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BINF-QUANTITY              PIC S9(9) COMP.
           05  BINF-TREATY-REF            PIC X(12).
           05  BINF-FILLER          PIC X(20).
