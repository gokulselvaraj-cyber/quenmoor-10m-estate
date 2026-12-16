      * ==================================================================
      * COPYBOOK : ACCS00VA - EMEA STORAGE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCS00VA.
           05  ACCS-REC-TYPE        PIC X(2).
           05  ACCS-ACCUMULATION-NO       PIC X(12).
           05  ACCS-STORAGE-REF           PIC X(10).
           05  ACCS-PRIORITY              PIC S9(9) COMP.
           05  ACCS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCS-CURRENCY-CODE         PIC X(3).
           05  ACCS-CREATED-TS            PIC X(26).
           05  ACCS-SURVEYOR-REF          PIC X(12).
           05  ACCS-PORT-OF-DISCHARGE     PIC X(5).
           05  ACCS-PERIL-CODE            PIC X(4).
           05  ACCS-EXPIRY-DATE           PIC 9(8).
           05  ACCS-EXPIRY-DATE-R REDEFINES ACCS-EXPIRY-DATE.
               10  ACCS-YYYY  PIC 9(4).
               10  ACCS-MM    PIC 99.
               10  ACCS-DD    PIC 99.
           05  ACCS-VOYAGE-REF            PIC X(16).
           05  ACCS-CREATED-BY            PIC X(12).
           05  ACCS-FILLER          PIC X(38).
