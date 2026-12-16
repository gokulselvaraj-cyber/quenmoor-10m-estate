      * ==================================================================
      * COPYBOOK : INVB00A3 - BROKER INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVB00A3.
           05  INVB-REC-TYPE        PIC X(2).
           05  INVB-INVOICE-NO            PIC X(12).
           05  INVB-BROKER-REF            PIC X(16).
           05  INVB-UPDATED-TS            PIC X(26).
           05  INVB-EFFECTIVE-DATE        PIC 9(8).
           05  INVB-EFFECTIVE-DATE-R REDEFINES INVB-EFFECTIVE-DATE.
               10  INVB-YYYY  PIC 9(4).
               10  INVB-MM    PIC 99.
               10  INVB-DD    PIC 99.
           05  INVB-PRIORITY              PIC S9(9) COMP.
           05  INVB-CURRENCY-CODE         PIC X(3).
           05  INVB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVB-LIEN-FLAG             PIC X.
           05  INVB-COUNTRY-CODE          PIC X(2).
           05  INVB-APPROVED-FLAG         PIC X.
           05  INVB-LINE-COUNT            PIC S9(9) COMP.
           05  INVB-FILLER          PIC X(19).
