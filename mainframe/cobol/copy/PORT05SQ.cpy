      * ==================================================================
      * COPYBOOK : PORT05SQ - APAC1TRANSIT PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORT05SQ.
           05  PORT-REC-TYPE        PIC X(2).
           05  PORT-PORT-NO               PIC X(12).
           05  PORT-TRANSIT-REF           PIC X(12).
           05  PORT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PORT-COUNTRY-CODE          PIC X(2).
           05  PORT-LINE-COUNT            PIC S9(9) COMP.
           05  PORT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PORT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORT-EXPIRY-DATE           PIC 9(8).
           05  PORT-EXPIRY-DATE-R REDEFINES PORT-EXPIRY-DATE.
               10  PORT-YYYY  PIC 9(4).
               10  PORT-MM    PIC 99.
               10  PORT-DD    PIC 99.
           05  PORT-UPDATED-TS            PIC X(26).
           05  PORT-PERIL-CODE            PIC X(4).
           05  PORT-VESSEL-NAME           PIC X(40).
           05  PORT-FILLER          PIC X(18).
