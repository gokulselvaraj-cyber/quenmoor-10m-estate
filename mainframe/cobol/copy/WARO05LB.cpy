      * ==================================================================
      * COPYBOOK : WARO05LB - APAC1OFFSHORE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARO05LB.
           05  WARO-REC-TYPE        PIC X(2).
           05  WARO-WARRANTY-NO           PIC X(12).
           05  WARO-OFFSHORE-REF          PIC X(12).
           05  WARO-PRIORITY              PIC S9(9) COMP.
           05  WARO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  WARO-LINE-COUNT            PIC S9(9) COMP.
           05  WARO-PORT-OF-LOADING       PIC X(5).
           05  WARO-CREATED-TS            PIC X(26).
           05  WARO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  WARO-COUNTRY-CODE          PIC X(2).
           05  WARO-BROKER-REF            PIC X(14).
           05  WARO-REMARKS               PIC X(120).
           05  WARO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARO-CANCELLED-FLAG        PIC X.
           05  WARO-FILLER          PIC X(39).
