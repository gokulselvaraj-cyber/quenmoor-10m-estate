      * ==================================================================
      * COPYBOOK : CLAT01E1 - APAC TRANSIT CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAT01E1.
           05  CLAT-REC-TYPE        PIC X(2).
           05  CLAT-CLAIM-NO              PIC X(12).
           05  CLAT-TRANSIT-REF           PIC X(10).
           05  CLAT-SURVEYOR-REF          PIC X(12).
           05  CLAT-REMARKS               PIC X(120).
           05  CLAT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAT-SETTLEMENT-DATE       PIC 9(8).
           05  CLAT-SETTLEMENT-DATE-R REDEFINES CLAT-SETTLEMENT-DATE.
               10  CLAT-YYYY  PIC 9(4).
               10  CLAT-MM    PIC 99.
               10  CLAT-DD    PIC 99.
           05  CLAT-CREATED-BY            PIC X(12).
           05  CLAT-UPDATED-TS            PIC X(26).
           05  CLAT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAT-CONTACT-EMAIL         PIC X(80).
           05  CLAT-EXPIRY-DATE           PIC 9(8).
           05  CLAT-EXPIRY-DATE-R REDEFINES CLAT-EXPIRY-DATE.
               10  CLAT-YYYY  PIC 9(4).
               10  CLAT-MM    PIC 99.
               10  CLAT-DD    PIC 99.
           05  CLAT-QUANTITY              PIC S9(9) COMP.
           05  CLAT-STATUS-CODE           PIC X(3).
           05  CLAT-FILLER          PIC X(17).
