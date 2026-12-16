      * ==================================================================
      * COPYBOOK : PREI01L5 - APAC INLAND PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREI01L5.
           05  PREI-REC-TYPE        PIC X(2).
           05  PREI-PREMIUM-NO            PIC X(12).
           05  PREI-INLAND-REF            PIC X(12).
           05  PREI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PREI-CREATED-TS            PIC X(26).
           05  PREI-COUNTRY-CODE          PIC X(2).
           05  PREI-CREATED-BY            PIC X(12).
           05  PREI-TREATY-REF            PIC X(12).
           05  PREI-BROKER-REF            PIC X(14).
           05  PREI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PREI-FILLER          PIC X(33).
