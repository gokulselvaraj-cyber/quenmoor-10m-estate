      * ==================================================================
      * COPYBOOK : CONI04MC - LEVANT INLAND CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONI04MC.
           05  CONI-REC-TYPE        PIC X(2).
           05  CONI-CONDITION-NO          PIC X(12).
           05  CONI-INLAND-REF            PIC X(12).
           05  CONI-VESSEL-NAME           PIC X(40).
           05  CONI-CURRENCY-CODE         PIC X(3).
           05  CONI-PORT-OF-LOADING       PIC X(5).
           05  CONI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONI-PORT-OF-DISCHARGE     PIC X(5).
           05  CONI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONI-STATUS-CODE           PIC X(3).
           05  CONI-COUNTRY-CODE          PIC X(2).
           05  CONI-TREATY-REF            PIC X(12).
           05  CONI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONI-CARGO-CLASS           PIC X(4).
           05  CONI-FILLER          PIC X(28).
