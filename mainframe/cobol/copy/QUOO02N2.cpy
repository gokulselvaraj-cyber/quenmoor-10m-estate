      * ==================================================================
      * COPYBOOK : QUOO02N2 - NORDIC OFFSHORE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOO02N2.
           05  QUOO-REC-TYPE        PIC X(2).
           05  QUOO-QUOTE-NO              PIC X(12).
           05  QUOO-OFFSHORE-REF          PIC X(16).
           05  QUOO-REMARKS               PIC X(120).
           05  QUOO-VOYAGE-REF            PIC X(16).
           05  QUOO-UPDATED-TS            PIC X(26).
           05  QUOO-CREATED-TS            PIC X(26).
           05  QUOO-EFFECTIVE-DATE        PIC 9(8).
           05  QUOO-EFFECTIVE-DATE-R REDEFINES QUOO-EFFECTIVE-DATE.
               10  QUOO-YYYY  PIC 9(4).
               10  QUOO-MM    PIC 99.
               10  QUOO-DD    PIC 99.
           05  QUOO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  QUOO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  QUOO-APPROVED-FLAG         PIC X.
           05  QUOO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOO-INSURED-NAME          PIC X(60).
           05  QUOO-FILLER          PIC X(30).
