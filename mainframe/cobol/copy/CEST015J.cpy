      * ==================================================================
      * COPYBOOK : CEST015J - APAC TRANSIT CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CEST015J.
           05  CEST-REC-TYPE        PIC X(2).
           05  CEST-CESSION-NO            PIC X(12).
           05  CEST-TRANSIT-REF           PIC X(10).
           05  CEST-PERIL-CODE            PIC X(4).
           05  CEST-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CEST-VESSEL-NAME           PIC X(40).
           05  CEST-TREATY-REF            PIC X(12).
           05  CEST-PORT-OF-LOADING       PIC X(5).
           05  CEST-LINE-COUNT            PIC S9(9) COMP.
           05  CEST-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CEST-CARGO-CLASS           PIC X(4).
           05  CEST-CANCELLED-FLAG        PIC X.
           05  CEST-FILLER          PIC X(23).
