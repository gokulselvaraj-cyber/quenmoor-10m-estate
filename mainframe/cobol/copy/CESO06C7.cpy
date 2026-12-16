      * ==================================================================
      * COPYBOOK : CESO06C7 - AMER1OFFSHORE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESO06C7.
           05  CESO-REC-TYPE        PIC X(2).
           05  CESO-CESSION-NO            PIC X(12).
           05  CESO-OFFSHORE-REF          PIC X(10).
           05  CESO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CESO-COUNTRY-CODE          PIC X(2).
           05  CESO-QUANTITY              PIC S9(9) COMP.
           05  CESO-TREATY-REF            PIC X(12).
           05  CESO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CESO-CURRENCY-CODE         PIC X(3).
           05  CESO-CANCELLED-FLAG        PIC X.
           05  CESO-PORT-OF-DISCHARGE     PIC X(5).
           05  CESO-CREATED-BY            PIC X(12).
           05  CESO-PORT-OF-LOADING       PIC X(5).
           05  CESO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CESO-FILLER          PIC X(23).
