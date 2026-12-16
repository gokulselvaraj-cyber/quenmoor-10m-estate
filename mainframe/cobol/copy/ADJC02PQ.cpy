      * ==================================================================
      * COPYBOOK : ADJC02PQ - NORDIC CARGO ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJC02PQ.
           05  ADJC-REC-TYPE        PIC X(2).
           05  ADJC-ADJUSTER-NO           PIC X(12).
           05  ADJC-CARGO-REF             PIC X(16).
           05  ADJC-VESSEL-NAME           PIC X(40).
           05  ADJC-SURVEYOR-REF          PIC X(12).
           05  ADJC-COUNTRY-CODE          PIC X(2).
           05  ADJC-APPROVED-FLAG         PIC X.
           05  ADJC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJC-QUANTITY              PIC S9(9) COMP.
           05  ADJC-PORT-OF-DISCHARGE     PIC X(5).
           05  ADJC-FILLER          PIC X(30).
