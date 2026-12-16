      * ==================================================================
      * COPYBOOK : CERO03WN - BALTIC OFFSHORE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERO03WN.
           05  CERO-REC-TYPE        PIC X(2).
           05  CERO-CERTIFICATE-NO        PIC X(12).
           05  CERO-OFFSHORE-REF          PIC X(16).
           05  CERO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CERO-COUNTRY-CODE          PIC X(2).
           05  CERO-INSURED-NAME          PIC X(60).
           05  CERO-QUANTITY              PIC S9(9) COMP.
           05  CERO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CERO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CERO-REMARKS               PIC X(120).
           05  CERO-FILLER          PIC X(39).
