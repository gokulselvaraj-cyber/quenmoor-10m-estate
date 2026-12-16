      * ==================================================================
      * COPYBOOK : PREO02IH - NORDIC OFFSHORE PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREO02IH.
           05  PREO-REC-TYPE        PIC X(2).
           05  PREO-PREMIUM-NO            PIC X(12).
           05  PREO-OFFSHORE-REF          PIC X(12).
           05  PREO-CARGO-CLASS           PIC X(4).
           05  PREO-STATUS-CODE           PIC X(3).
           05  PREO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PREO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PREO-PRIORITY              PIC S9(9) COMP.
           05  PREO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PREO-TREATY-REF            PIC X(12).
           05  PREO-PERIL-CODE            PIC X(4).
           05  PREO-PORT-OF-DISCHARGE     PIC X(5).
           05  PREO-FILLER          PIC X(33).
