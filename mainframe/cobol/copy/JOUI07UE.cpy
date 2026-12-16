      * ==================================================================
      * COPYBOOK : JOUI07UE - GULF1INLAND JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUI07UE.
           05  JOUI-REC-TYPE        PIC X(2).
           05  JOUI-JOURNAL-NO            PIC X(12).
           05  JOUI-INLAND-REF            PIC X(16).
           05  JOUI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  JOUI-VESSEL-NAME           PIC X(40).
           05  JOUI-REMARKS               PIC X(120).
           05  JOUI-CARGO-CLASS           PIC X(4).
           05  JOUI-PRIORITY              PIC S9(9) COMP.
           05  JOUI-PERIL-CODE            PIC X(4).
           05  JOUI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUI-UPDATED-TS            PIC X(26).
           05  JOUI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  JOUI-PORT-OF-LOADING       PIC X(5).
           05  JOUI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  JOUI-BROKER-REF            PIC X(14).
           05  JOUI-FILLER          PIC X(30).
