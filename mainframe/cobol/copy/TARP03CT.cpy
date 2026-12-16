      * ==================================================================
      * COPYBOOK : TARP03CT - GULF PROJECT TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARP03CT.
           05  TARP-REC-TYPE        PIC X(2).
           05  TARP-TARIFF-NO             PIC X(12).
           05  TARP-PROJECT-REF           PIC X(10).
           05  TARP-TREATY-REF            PIC X(12).
           05  TARP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TARP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TARP-PORT-OF-LOADING       PIC X(5).
           05  TARP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TARP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TARP-BROKER-REF            PIC X(14).
           05  TARP-CANCELLED-FLAG        PIC X.
           05  TARP-REMARKS               PIC X(120).
           05  TARP-FILLER          PIC X(21).
