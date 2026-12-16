      * ==================================================================
      * COPYBOOK : WARI07FZ - IBERIA1INLAND WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARI07FZ.
           05  WARI-REC-TYPE        PIC X(2).
           05  WARI-WARRANTY-NO           PIC X(12).
           05  WARI-INLAND-REF            PIC X(10).
           05  WARI-COUNTRY-CODE          PIC X(2).
           05  WARI-CREATED-TS            PIC X(26).
           05  WARI-PORT-OF-LOADING       PIC X(5).
           05  WARI-BROKER-REF            PIC X(14).
           05  WARI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  WARI-PERIL-CODE            PIC X(4).
           05  WARI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  WARI-CREATED-BY            PIC X(12).
           05  WARI-FILLER          PIC X(39).
