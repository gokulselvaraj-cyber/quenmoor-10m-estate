      * ==================================================================
      * COPYBOOK : EXCT00S3 - EMEA TRANSIT EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCT00S3.
           05  EXCT-REC-TYPE        PIC X(2).
           05  EXCT-EXCESS-NO             PIC X(12).
           05  EXCT-TRANSIT-REF           PIC X(10).
           05  EXCT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCT-VOYAGE-REF            PIC X(16).
           05  EXCT-CURRENCY-CODE         PIC X(3).
           05  EXCT-UPDATED-TS            PIC X(26).
           05  EXCT-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCT-EFFECTIVE-DATE        PIC 9(8).
           05  EXCT-EFFECTIVE-DATE-R REDEFINES EXCT-EFFECTIVE-DATE.
               10  EXCT-YYYY  PIC 9(4).
               10  EXCT-MM    PIC 99.
               10  EXCT-DD    PIC 99.
           05  EXCT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCT-CONTACT-EMAIL         PIC X(80).
           05  EXCT-FILLER          PIC X(19).
