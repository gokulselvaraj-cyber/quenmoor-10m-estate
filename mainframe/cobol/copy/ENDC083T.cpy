      * ==================================================================
      * COPYBOOK : ENDC083T - GULF1CARGO ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDC083T.
           05  ENDC-REC-TYPE        PIC X(2).
           05  ENDC-ENDORSEMENT-NO        PIC X(12).
           05  ENDC-CARGO-REF             PIC X(12).
           05  ENDC-PORT-OF-DISCHARGE     PIC X(5).
           05  ENDC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ENDC-CURRENCY-CODE         PIC X(3).
           05  ENDC-PORT-OF-LOADING       PIC X(5).
           05  ENDC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ENDC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ENDC-LIEN-FLAG             PIC X.
           05  ENDC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDC-TREATY-REF            PIC X(12).
           05  ENDC-COUNTRY-CODE          PIC X(2).
           05  ENDC-CARGO-CLASS           PIC X(4).
           05  ENDC-FILLER          PIC X(33).
