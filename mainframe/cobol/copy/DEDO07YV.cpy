      * ==================================================================
      * COPYBOOK : DEDO07YV - GULF1OFFSHORE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDO07YV.
           05  DEDO-REC-TYPE        PIC X(2).
           05  DEDO-DEDUCTIBLE-NO         PIC X(12).
           05  DEDO-OFFSHORE-REF          PIC X(10).
           05  DEDO-SURVEYOR-REF          PIC X(12).
           05  DEDO-COUNTRY-CODE          PIC X(2).
           05  DEDO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDO-LIEN-FLAG             PIC X.
           05  DEDO-CONTACT-EMAIL         PIC X(80).
           05  DEDO-CURRENCY-CODE         PIC X(3).
           05  DEDO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEDO-BROKER-REF            PIC X(14).
           05  DEDO-FILLER          PIC X(23).
