      * ==================================================================
      * COPYBOOK : CEST065J - AMER1TRANSIT CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CEST065J.
           05  CEST-REC-TYPE        PIC X(2).
           05  CEST-CESSION-NO            PIC X(12).
           05  CEST-TRANSIT-REF           PIC X(16).
           05  CEST-SURVEYOR-REF          PIC X(12).
           05  CEST-PRIORITY              PIC S9(9) COMP.
           05  CEST-INSURED-NAME          PIC X(60).
           05  CEST-EFFECTIVE-DATE        PIC 9(8).
           05  CEST-EFFECTIVE-DATE-R REDEFINES CEST-EFFECTIVE-DATE.
               10  CEST-YYYY  PIC 9(4).
               10  CEST-MM    PIC 99.
               10  CEST-DD    PIC 99.
           05  CEST-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CEST-CURRENCY-CODE         PIC X(3).
           05  CEST-STATUS-CODE           PIC X(3).
           05  CEST-CONTACT-EMAIL         PIC X(80).
           05  CEST-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CEST-UPDATED-TS            PIC X(26).
           05  CEST-COUNTRY-CODE          PIC X(2).
           05  CEST-FILLER          PIC X(23).
