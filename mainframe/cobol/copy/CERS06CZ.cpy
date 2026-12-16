      * ==================================================================
      * COPYBOOK : CERS06CZ - AMER1STORAGE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERS06CZ.
           05  CERS-REC-TYPE        PIC X(2).
           05  CERS-CERTIFICATE-NO        PIC X(12).
           05  CERS-STORAGE-REF           PIC X(12).
           05  CERS-REMARKS               PIC X(120).
           05  CERS-COUNTRY-CODE          PIC X(2).
           05  CERS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CERS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CERS-INSURED-NAME          PIC X(60).
           05  CERS-UPDATED-TS            PIC X(26).
           05  CERS-APPROVED-FLAG         PIC X.
           05  CERS-FILLER          PIC X(27).
