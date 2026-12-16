      * ==================================================================
      * COPYBOOK : VEST03MD - GULF TRANSIT VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VEST03MD.
           05  VEST-REC-TYPE        PIC X(2).
           05  VEST-VESSEL-NO             PIC X(12).
           05  VEST-TRANSIT-REF           PIC X(16).
           05  VEST-PORT-OF-DISCHARGE     PIC X(5).
           05  VEST-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VEST-EFFECTIVE-DATE        PIC 9(8).
           05  VEST-EFFECTIVE-DATE-R REDEFINES VEST-EFFECTIVE-DATE.
               10  VEST-YYYY  PIC 9(4).
               10  VEST-MM    PIC 99.
               10  VEST-DD    PIC 99.
           05  VEST-BROKER-REF            PIC X(14).
           05  VEST-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VEST-EXPIRY-DATE           PIC 9(8).
           05  VEST-EXPIRY-DATE-R REDEFINES VEST-EXPIRY-DATE.
               10  VEST-YYYY  PIC 9(4).
               10  VEST-MM    PIC 99.
               10  VEST-DD    PIC 99.
           05  VEST-STATUS-CODE           PIC X(3).
           05  VEST-CREATED-BY            PIC X(12).
           05  VEST-COUNTRY-CODE          PIC X(2).
           05  VEST-CANCELLED-FLAG        PIC X.
           05  VEST-VOYAGE-REF            PIC X(16).
           05  VEST-FILLER          PIC X(29).
