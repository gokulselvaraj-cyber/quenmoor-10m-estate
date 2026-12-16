      * ==================================================================
      * COPYBOOK : INSR06BS - AMER1REINSURANCE INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSR06BS.
           05  INSR-REC-TYPE        PIC X(2).
           05  INSR-INSTALMENT-NO         PIC X(12).
           05  INSR-REINSURANCE-REF       PIC X(12).
           05  INSR-PRIORITY              PIC S9(9) COMP.
           05  INSR-BROKER-REF            PIC X(14).
           05  INSR-PORT-OF-LOADING       PIC X(5).
           05  INSR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSR-COUNTRY-CODE          PIC X(2).
           05  INSR-PERIL-CODE            PIC X(4).
           05  INSR-REMARKS               PIC X(120).
           05  INSR-APPROVED-FLAG         PIC X.
           05  INSR-STATUS-CODE           PIC X(3).
           05  INSR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSR-CURRENCY-CODE         PIC X(3).
           05  INSR-QUANTITY              PIC S9(9) COMP.
           05  INSR-FILLER          PIC X(32).
