      * ==================================================================
      * COPYBOOK : VESB06HP - AMER1BROKER VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESB06HP.
           05  VESB-REC-TYPE        PIC X(2).
           05  VESB-VESSEL-NO             PIC X(12).
           05  VESB-BROKER-REF            PIC X(10).
           05  VESB-COUNTRY-CODE          PIC X(2).
           05  VESB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESB-REMARKS               PIC X(120).
           05  VESB-EFFECTIVE-DATE        PIC 9(8).
           05  VESB-EFFECTIVE-DATE-R REDEFINES VESB-EFFECTIVE-DATE.
               10  VESB-YYYY  PIC 9(4).
               10  VESB-MM    PIC 99.
               10  VESB-DD    PIC 99.
           05  VESB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VESB-EXPIRY-DATE           PIC 9(8).
           05  VESB-EXPIRY-DATE-R REDEFINES VESB-EXPIRY-DATE.
               10  VESB-YYYY  PIC 9(4).
               10  VESB-MM    PIC 99.
               10  VESB-DD    PIC 99.
           05  VESB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VESB-QUANTITY              PIC S9(9) COMP.
           05  VESB-FILLER          PIC X(29).
