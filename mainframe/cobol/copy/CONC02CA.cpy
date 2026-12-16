      * ==================================================================
      * COPYBOOK : CONC02CA - NORDIC CARGO CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONC02CA.
           05  CONC-REC-TYPE        PIC X(2).
           05  CONC-CONTAINER-NO          PIC X(12).
           05  CONC-CARGO-REF             PIC X(16).
           05  CONC-CANCELLED-FLAG        PIC X.
           05  CONC-LIEN-FLAG             PIC X.
           05  CONC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONC-APPROVED-FLAG         PIC X.
           05  CONC-LINE-COUNT            PIC S9(9) COMP.
           05  CONC-CARGO-CLASS           PIC X(4).
           05  CONC-VESSEL-NAME           PIC X(40).
           05  CONC-FILLER          PIC X(26).
