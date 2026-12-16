      * ==================================================================
      * COPYBOOK : BORT010X - EMEA TRANSIT BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORT010X.
           05  BORT-REC-TYPE        PIC X(2).
           05  BORT-BORDEREAU-NO          PIC X(12).
           05  BORT-TRANSIT-REF           PIC X(16).
           05  BORT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BORT-EFFECTIVE-DATE        PIC 9(8).
           05  BORT-EFFECTIVE-DATE-R REDEFINES BORT-EFFECTIVE-DATE.
               10  BORT-YYYY  PIC 9(4).
               10  BORT-MM    PIC 99.
               10  BORT-DD    PIC 99.
           05  BORT-SETTLEMENT-DATE       PIC 9(8).
           05  BORT-SETTLEMENT-DATE-R REDEFINES BORT-SETTLEMENT-DATE.
               10  BORT-YYYY  PIC 9(4).
               10  BORT-MM    PIC 99.
               10  BORT-DD    PIC 99.
           05  BORT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BORT-VESSEL-NAME           PIC X(40).
           05  BORT-COUNTRY-CODE          PIC X(2).
           05  BORT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORT-CANCELLED-FLAG        PIC X.
           05  BORT-BROKER-REF            PIC X(14).
           05  BORT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORT-FILLER          PIC X(25).
