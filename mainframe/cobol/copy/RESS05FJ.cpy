      * ==================================================================
      * COPYBOOK : RESS05FJ - EMEA1STORAGE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESS05FJ.
           05  RESS-REC-TYPE        PIC X(2).
           05  RESS-RESERVE-NO            PIC X(12).
           05  RESS-STORAGE-REF           PIC X(12).
           05  RESS-CURRENCY-CODE         PIC X(3).
           05  RESS-CONTACT-EMAIL         PIC X(80).
           05  RESS-VESSEL-NAME           PIC X(40).
           05  RESS-APPROVED-FLAG         PIC X.
           05  RESS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RESS-CREATED-TS            PIC X(26).
           05  RESS-EXPIRY-DATE           PIC 9(8).
           05  RESS-EXPIRY-DATE-R REDEFINES RESS-EXPIRY-DATE.
               10  RESS-YYYY  PIC 9(4).
               10  RESS-MM    PIC 99.
               10  RESS-DD    PIC 99.
           05  RESS-EFFECTIVE-DATE        PIC 9(8).
           05  RESS-EFFECTIVE-DATE-R REDEFINES RESS-EFFECTIVE-DATE.
               10  RESS-YYYY  PIC 9(4).
               10  RESS-MM    PIC 99.
               10  RESS-DD    PIC 99.
           05  RESS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RESS-FILLER          PIC X(23).
