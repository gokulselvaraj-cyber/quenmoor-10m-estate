      * ==================================================================
      * COPYBOOK : PORT01WQ - AMER TRANSIT PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORT01WQ.
           05  PORT-REC-TYPE        PIC X(2).
           05  PORT-PORT-NO               PIC X(12).
           05  PORT-TRANSIT-REF           PIC X(10).
           05  PORT-REMARKS               PIC X(120).
           05  PORT-INSURED-NAME          PIC X(60).
           05  PORT-CARGO-CLASS           PIC X(4).
           05  PORT-EFFECTIVE-DATE        PIC 9(8).
           05  PORT-EFFECTIVE-DATE-R REDEFINES PORT-EFFECTIVE-DATE.
               10  PORT-YYYY  PIC 9(4).
               10  PORT-MM    PIC 99.
               10  PORT-DD    PIC 99.
           05  PORT-CURRENCY-CODE         PIC X(3).
           05  PORT-VESSEL-NAME           PIC X(40).
           05  PORT-COUNTRY-CODE          PIC X(2).
           05  PORT-QUANTITY              PIC S9(9) COMP.
           05  PORT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PORT-FILLER          PIC X(18).
