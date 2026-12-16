      * ==================================================================
      * COPYBOOK : HOLC04IN - LEVANT CARGO HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLC04IN.
           05  HOLC-REC-TYPE        PIC X(2).
           05  HOLC-HOLD-NO               PIC X(12).
           05  HOLC-CARGO-REF             PIC X(10).
           05  HOLC-LIEN-FLAG             PIC X.
           05  HOLC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  HOLC-PORT-OF-LOADING       PIC X(5).
           05  HOLC-CURRENCY-CODE         PIC X(3).
           05  HOLC-TREATY-REF            PIC X(12).
           05  HOLC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  HOLC-STATUS-CODE           PIC X(3).
           05  HOLC-BROKER-REF            PIC X(14).
           05  HOLC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  HOLC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  HOLC-INSURED-NAME          PIC X(60).
           05  HOLC-CREATED-BY            PIC X(12).
           05  HOLC-FILLER          PIC X(39).
