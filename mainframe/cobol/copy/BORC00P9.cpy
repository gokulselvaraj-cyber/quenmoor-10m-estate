      * ==================================================================
      * COPYBOOK : BORC00P9 - EMEA CARGO BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORC00P9.
           05  BORC-REC-TYPE        PIC X(2).
           05  BORC-BORDEREAU-NO          PIC X(12).
           05  BORC-CARGO-REF             PIC X(10).
           05  BORC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORC-VOYAGE-REF            PIC X(16).
           05  BORC-PORT-OF-LOADING       PIC X(5).
           05  BORC-STATUS-CODE           PIC X(3).
           05  BORC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BORC-TREATY-REF            PIC X(12).
           05  BORC-PORT-OF-DISCHARGE     PIC X(5).
           05  BORC-INSURED-NAME          PIC X(60).
           05  BORC-CONTACT-EMAIL         PIC X(80).
           05  BORC-FILLER          PIC X(37).
