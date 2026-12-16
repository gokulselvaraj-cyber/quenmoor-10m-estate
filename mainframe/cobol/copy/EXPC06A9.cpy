      * ==================================================================
      * COPYBOOK : EXPC06A9 - AMER1CARGO EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPC06A9.
           05  EXPC-REC-TYPE        PIC X(2).
           05  EXPC-EXPOSURE-NO           PIC X(12).
           05  EXPC-CARGO-REF             PIC X(12).
           05  EXPC-CONTACT-EMAIL         PIC X(80).
           05  EXPC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXPC-TREATY-REF            PIC X(12).
           05  EXPC-PORT-OF-LOADING       PIC X(5).
           05  EXPC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXPC-CREATED-TS            PIC X(26).
           05  EXPC-VESSEL-NAME           PIC X(40).
           05  EXPC-FILLER          PIC X(25).
