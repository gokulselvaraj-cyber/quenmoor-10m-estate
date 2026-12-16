      * ==================================================================
      * COPYBOOK : DEDO05QV - APAC1OFFSHORE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDO05QV.
           05  DEDO-REC-TYPE        PIC X(2).
           05  DEDO-DEDUCTIBLE-NO         PIC X(12).
           05  DEDO-OFFSHORE-REF          PIC X(10).
           05  DEDO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEDO-COUNTRY-CODE          PIC X(2).
           05  DEDO-VOYAGE-REF            PIC X(16).
           05  DEDO-PORT-OF-LOADING       PIC X(5).
           05  DEDO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEDO-BROKER-REF            PIC X(14).
           05  DEDO-REMARKS               PIC X(120).
           05  DEDO-CONTACT-EMAIL         PIC X(80).
           05  DEDO-FILLER          PIC X(23).
