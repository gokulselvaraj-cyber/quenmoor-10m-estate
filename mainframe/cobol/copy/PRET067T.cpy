      * ==================================================================
      * COPYBOOK : PRET067T - AMER1TRANSIT PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PRET067T.
           05  PRET-REC-TYPE        PIC X(2).
           05  PRET-PREMIUM-NO            PIC X(12).
           05  PRET-TRANSIT-REF           PIC X(12).
           05  PRET-CONTACT-EMAIL         PIC X(80).
           05  PRET-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PRET-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PRET-CREATED-BY            PIC X(12).
           05  PRET-TREATY-REF            PIC X(12).
           05  PRET-STATUS-CODE           PIC X(3).
           05  PRET-SETTLEMENT-DATE       PIC 9(8).
           05  PRET-SETTLEMENT-DATE-R REDEFINES PRET-SETTLEMENT-DATE.
               10  PRET-YYYY  PIC 9(4).
               10  PRET-MM    PIC 99.
               10  PRET-DD    PIC 99.
           05  PRET-CREATED-TS            PIC X(26).
           05  PRET-FILLER          PIC X(33).
