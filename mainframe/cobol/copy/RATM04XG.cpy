      * ==================================================================
      * COPYBOOK : RATM04XG - LEVANT MARINE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATM04XG.
           05  RATM-REC-TYPE        PIC X(2).
           05  RATM-RATE-NO               PIC X(12).
           05  RATM-MARINE-REF            PIC X(12).
           05  RATM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RATM-PORT-OF-LOADING       PIC X(5).
           05  RATM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RATM-PERIL-CODE            PIC X(4).
           05  RATM-VESSEL-NAME           PIC X(40).
           05  RATM-PRIORITY              PIC S9(9) COMP.
           05  RATM-CONTACT-EMAIL         PIC X(80).
           05  RATM-CARGO-CLASS           PIC X(4).
           05  RATM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATM-FILLER          PIC X(20).
