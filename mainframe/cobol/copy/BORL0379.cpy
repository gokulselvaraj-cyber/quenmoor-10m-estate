      * ==================================================================
      * COPYBOOK : BORL0379 - IBERIA LIABILITY BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORL0379.
           05  BORL-REC-TYPE        PIC X(2).
           05  BORL-BORDEREAU-NO          PIC X(12).
           05  BORL-LIABILITY-REF         PIC X(16).
           05  BORL-CURRENCY-CODE         PIC X(3).
           05  BORL-PERIL-CODE            PIC X(4).
           05  BORL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORL-VOYAGE-REF            PIC X(16).
           05  BORL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BORL-CARGO-CLASS           PIC X(4).
           05  BORL-CONTACT-EMAIL         PIC X(80).
           05  BORL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BORL-FILLER          PIC X(37).
