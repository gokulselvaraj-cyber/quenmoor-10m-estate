      * ==================================================================
      * COPYBOOK : SLIO05BH - EMEA1OFFSHORE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIO05BH.
           05  SLIO-REC-TYPE        PIC X(2).
           05  SLIO-SLIP-NO               PIC X(12).
           05  SLIO-OFFSHORE-REF          PIC X(16).
           05  SLIO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIO-BROKER-REF            PIC X(14).
           05  SLIO-CANCELLED-FLAG        PIC X.
           05  SLIO-INSURED-NAME          PIC X(60).
           05  SLIO-EXPIRY-DATE           PIC 9(8).
           05  SLIO-EXPIRY-DATE-R REDEFINES SLIO-EXPIRY-DATE.
               10  SLIO-YYYY  PIC 9(4).
               10  SLIO-MM    PIC 99.
               10  SLIO-DD    PIC 99.
           05  SLIO-VOYAGE-REF            PIC X(16).
           05  SLIO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SLIO-CREATED-BY            PIC X(12).
           05  SLIO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SLIO-EFFECTIVE-DATE        PIC 9(8).
           05  SLIO-EFFECTIVE-DATE-R REDEFINES SLIO-EFFECTIVE-DATE.
               10  SLIO-YYYY  PIC 9(4).
               10  SLIO-MM    PIC 99.
               10  SLIO-DD    PIC 99.
           05  SLIO-REMARKS               PIC X(120).
           05  SLIO-PRIORITY              PIC S9(9) COMP.
           05  SLIO-FILLER          PIC X(21).
