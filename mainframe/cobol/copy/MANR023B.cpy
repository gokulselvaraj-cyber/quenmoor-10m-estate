      * ==================================================================
      * COPYBOOK : MANR023B - AMER REINSURANCE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANR023B.
           05  MANR-REC-TYPE        PIC X(2).
           05  MANR-MANIFEST-NO           PIC X(12).
           05  MANR-REINSURANCE-REF       PIC X(10).
           05  MANR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  MANR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  MANR-VOYAGE-REF            PIC X(16).
           05  MANR-REMARKS               PIC X(120).
           05  MANR-CREATED-BY            PIC X(12).
           05  MANR-SURVEYOR-REF          PIC X(12).
           05  MANR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  MANR-COUNTRY-CODE          PIC X(2).
           05  MANR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  MANR-CANCELLED-FLAG        PIC X.
           05  MANR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  MANR-FILLER          PIC X(39).
