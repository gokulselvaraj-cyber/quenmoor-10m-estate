      * ==================================================================
      * COPYBOOK : PAYL03FG - GULF LIABILITY PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYL03FG.
           05  PAYL-REC-TYPE        PIC X(2).
           05  PAYL-PAYMENT-NO            PIC X(12).
           05  PAYL-LIABILITY-REF         PIC X(12).
           05  PAYL-CONTACT-EMAIL         PIC X(80).
           05  PAYL-PERIL-CODE            PIC X(4).
           05  PAYL-CREATED-BY            PIC X(12).
           05  PAYL-COUNTRY-CODE          PIC X(2).
           05  PAYL-BROKER-REF            PIC X(14).
           05  PAYL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYL-QUANTITY              PIC S9(9) COMP.
           05  PAYL-CREATED-TS            PIC X(26).
           05  PAYL-EFFECTIVE-DATE        PIC 9(8).
           05  PAYL-EFFECTIVE-DATE-R REDEFINES PAYL-EFFECTIVE-DATE.
               10  PAYL-YYYY  PIC 9(4).
               10  PAYL-MM    PIC 99.
               10  PAYL-DD    PIC 99.
           05  PAYL-CURRENCY-CODE         PIC X(3).
           05  PAYL-VESSEL-NAME           PIC X(40).
           05  PAYL-FILLER          PIC X(20).
