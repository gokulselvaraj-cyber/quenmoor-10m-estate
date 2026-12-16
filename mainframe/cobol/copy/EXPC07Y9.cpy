      * ==================================================================
      * COPYBOOK : EXPC07Y9 - GULF1CARGO EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPC07Y9.
           05  EXPC-REC-TYPE        PIC X(2).
           05  EXPC-EXPOSURE-NO           PIC X(12).
           05  EXPC-CARGO-REF             PIC X(12).
           05  EXPC-PERIL-CODE            PIC X(4).
           05  EXPC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXPC-CONTACT-EMAIL         PIC X(80).
           05  EXPC-UPDATED-TS            PIC X(26).
           05  EXPC-VESSEL-NAME           PIC X(40).
           05  EXPC-REMARKS               PIC X(120).
           05  EXPC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPC-CARGO-CLASS           PIC X(4).
           05  EXPC-PORT-OF-DISCHARGE     PIC X(5).
           05  EXPC-STATUS-CODE           PIC X(3).
           05  EXPC-BROKER-REF            PIC X(14).
           05  EXPC-LIEN-FLAG             PIC X.
           05  EXPC-FILLER          PIC X(25).
