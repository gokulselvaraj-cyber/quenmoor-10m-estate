      * ==================================================================
      * COPYBOOK : PREP014H - APAC PROJECT PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREP014H.
           05  PREP-REC-TYPE        PIC X(2).
           05  PREP-PREMIUM-NO            PIC X(12).
           05  PREP-PROJECT-REF           PIC X(10).
           05  PREP-LIEN-FLAG             PIC X.
           05  PREP-BROKER-REF            PIC X(14).
           05  PREP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREP-CANCELLED-FLAG        PIC X.
           05  PREP-CARGO-CLASS           PIC X(4).
           05  PREP-UPDATED-TS            PIC X(26).
           05  PREP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PREP-PRIORITY              PIC S9(9) COMP.
           05  PREP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PREP-QUANTITY              PIC S9(9) COMP.
           05  PREP-FILLER          PIC X(33).
