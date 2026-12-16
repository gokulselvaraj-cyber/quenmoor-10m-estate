      * ==================================================================
      * COPYBOOK : RENT06SH - NORDIC1TRANSIT RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENT06SH.
           05  RENT-REC-TYPE        PIC X(2).
           05  RENT-RENEWAL-NO            PIC X(12).
           05  RENT-TRANSIT-REF           PIC X(10).
           05  RENT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENT-EXPIRY-DATE           PIC 9(8).
           05  RENT-EXPIRY-DATE-R REDEFINES RENT-EXPIRY-DATE.
               10  RENT-YYYY  PIC 9(4).
               10  RENT-MM    PIC 99.
               10  RENT-DD    PIC 99.
           05  RENT-COUNTRY-CODE          PIC X(2).
           05  RENT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENT-TREATY-REF            PIC X(12).
           05  RENT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RENT-QUANTITY              PIC S9(9) COMP.
           05  RENT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RENT-BROKER-REF            PIC X(14).
           05  RENT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RENT-FILLER          PIC X(33).
