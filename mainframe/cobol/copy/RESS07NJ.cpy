      * ==================================================================
      * COPYBOOK : RESS07NJ - IBERIA1STORAGE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESS07NJ.
           05  RESS-REC-TYPE        PIC X(2).
           05  RESS-RESERVE-NO            PIC X(12).
           05  RESS-STORAGE-REF           PIC X(16).
           05  RESS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RESS-REMARKS               PIC X(120).
           05  RESS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RESS-VESSEL-NAME           PIC X(40).
           05  RESS-LIEN-FLAG             PIC X.
           05  RESS-CONTACT-EMAIL         PIC X(80).
           05  RESS-COUNTRY-CODE          PIC X(2).
           05  RESS-EXPIRY-DATE           PIC 9(8).
           05  RESS-EXPIRY-DATE-R REDEFINES RESS-EXPIRY-DATE.
               10  RESS-YYYY  PIC 9(4).
               10  RESS-MM    PIC 99.
               10  RESS-DD    PIC 99.
           05  RESS-CURRENCY-CODE         PIC X(3).
           05  RESS-LINE-COUNT            PIC S9(9) COMP.
           05  RESS-INSURED-NAME          PIC X(60).
           05  RESS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RESS-FILLER          PIC X(23).
