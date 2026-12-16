      * ==================================================================
      * COPYBOOK : EXCH02Q3 - NORDIC HULL EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCH02Q3.
           05  EXCH-REC-TYPE        PIC X(2).
           05  EXCH-EXCESS-NO             PIC X(12).
           05  EXCH-HULL-REF              PIC X(10).
           05  EXCH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCH-APPROVED-FLAG         PIC X.
           05  EXCH-CURRENCY-CODE         PIC X(3).
           05  EXCH-EFFECTIVE-DATE        PIC 9(8).
           05  EXCH-EFFECTIVE-DATE-R REDEFINES EXCH-EFFECTIVE-DATE.
               10  EXCH-YYYY  PIC 9(4).
               10  EXCH-MM    PIC 99.
               10  EXCH-DD    PIC 99.
           05  EXCH-EXPIRY-DATE           PIC 9(8).
           05  EXCH-EXPIRY-DATE-R REDEFINES EXCH-EXPIRY-DATE.
               10  EXCH-YYYY  PIC 9(4).
               10  EXCH-MM    PIC 99.
               10  EXCH-DD    PIC 99.
           05  EXCH-CANCELLED-FLAG        PIC X.
           05  EXCH-TREATY-REF            PIC X(12).
           05  EXCH-LIEN-FLAG             PIC X.
           05  EXCH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCH-COUNTRY-CODE          PIC X(2).
           05  EXCH-FILLER          PIC X(19).
