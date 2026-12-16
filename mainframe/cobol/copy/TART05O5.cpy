      * ==================================================================
      * COPYBOOK : TART05O5 - APAC1TRANSIT TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TART05O5.
           05  TART-REC-TYPE        PIC X(2).
           05  TART-TARIFF-NO             PIC X(12).
           05  TART-TRANSIT-REF           PIC X(12).
           05  TART-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TART-SETTLEMENT-DATE       PIC 9(8).
           05  TART-SETTLEMENT-DATE-R REDEFINES TART-SETTLEMENT-DATE.
               10  TART-YYYY  PIC 9(4).
               10  TART-MM    PIC 99.
               10  TART-DD    PIC 99.
           05  TART-REMARKS               PIC X(120).
           05  TART-BROKER-REF            PIC X(14).
           05  TART-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TART-PORT-OF-LOADING       PIC X(5).
           05  TART-VOYAGE-REF            PIC X(16).
           05  TART-STATUS-CODE           PIC X(3).
           05  TART-FILLER          PIC X(21).
