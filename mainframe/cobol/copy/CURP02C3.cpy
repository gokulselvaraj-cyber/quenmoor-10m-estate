      * ==================================================================
      * COPYBOOK : CURP02C3 - NORDIC PROJECT CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURP02C3.
           05  CURP-REC-TYPE        PIC X(2).
           05  CURP-CURRENCY-NO           PIC X(12).
           05  CURP-PROJECT-REF           PIC X(12).
           05  CURP-PERIL-CODE            PIC X(4).
           05  CURP-COUNTRY-CODE          PIC X(2).
           05  CURP-CREATED-TS            PIC X(26).
           05  CURP-UPDATED-TS            PIC X(26).
           05  CURP-LIEN-FLAG             PIC X.
           05  CURP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURP-CURRENCY-CODE         PIC X(3).
           05  CURP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CURP-INSURED-NAME          PIC X(60).
           05  CURP-FILLER          PIC X(19).
