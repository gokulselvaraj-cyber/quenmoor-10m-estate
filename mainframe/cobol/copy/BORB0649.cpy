      * ==================================================================
      * COPYBOOK : BORB0649 - AMER1BROKER BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORB0649.
           05  BORB-REC-TYPE        PIC X(2).
           05  BORB-BORDEREAU-NO          PIC X(12).
           05  BORB-BROKER-REF            PIC X(16).
           05  BORB-COUNTRY-CODE          PIC X(2).
           05  BORB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORB-UPDATED-TS            PIC X(26).
           05  BORB-REMARKS               PIC X(120).
           05  BORB-PRIORITY              PIC S9(9) COMP.
           05  BORB-CARGO-CLASS           PIC X(4).
           05  BORB-VOYAGE-REF            PIC X(16).
           05  BORB-PORT-OF-LOADING       PIC X(5).
           05  BORB-SURVEYOR-REF          PIC X(12).
           05  BORB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BORB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BORB-VESSEL-NAME           PIC X(40).
           05  BORB-FILLER          PIC X(25).
