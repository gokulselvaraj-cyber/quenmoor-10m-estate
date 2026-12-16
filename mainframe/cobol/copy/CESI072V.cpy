      * ==================================================================
      * COPYBOOK : CESI072V - NORDIC1INLAND CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESI072V.
           05  CESI-REC-TYPE        PIC X(2).
           05  CESI-CESSION-NO            PIC X(12).
           05  CESI-INLAND-REF            PIC X(16).
           05  CESI-APPROVED-FLAG         PIC X.
           05  CESI-INSURED-NAME          PIC X(60).
           05  CESI-UPDATED-TS            PIC X(26).
           05  CESI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CESI-VESSEL-NAME           PIC X(40).
           05  CESI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CESI-STATUS-CODE           PIC X(3).
           05  CESI-PERIL-CODE            PIC X(4).
           05  CESI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CESI-COUNTRY-CODE          PIC X(2).
           05  CESI-FILLER          PIC X(23).
