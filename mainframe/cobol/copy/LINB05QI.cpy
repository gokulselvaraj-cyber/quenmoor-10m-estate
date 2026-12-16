      * ==================================================================
      * COPYBOOK : LINB05QI - APAC1BROKER LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINB05QI.
           05  LINB-REC-TYPE        PIC X(2).
           05  LINB-LINESLIP-NO           PIC X(12).
           05  LINB-BROKER-REF            PIC X(10).
           05  LINB-PERIL-CODE            PIC X(4).
           05  LINB-CREATED-BY            PIC X(12).
           05  LINB-COUNTRY-CODE          PIC X(2).
           05  LINB-CARGO-CLASS           PIC X(4).
           05  LINB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINB-VESSEL-NAME           PIC X(40).
           05  LINB-TREATY-REF            PIC X(12).
           05  LINB-FILLER          PIC X(34).
