      * ==================================================================
      * COPYBOOK : SLII03U5 - GULF INLAND SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLII03U5.
           05  SLII-REC-TYPE        PIC X(2).
           05  SLII-SLIP-NO               PIC X(12).
           05  SLII-INLAND-REF            PIC X(10).
           05  SLII-INSURED-NAME          PIC X(60).
           05  SLII-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SLII-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SLII-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLII-PORT-OF-LOADING       PIC X(5).
           05  SLII-CARGO-CLASS           PIC X(4).
           05  SLII-LIEN-FLAG             PIC X.
           05  SLII-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SLII-FILLER          PIC X(21).
