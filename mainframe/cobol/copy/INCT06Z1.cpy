      * ==================================================================
      * COPYBOOK : INCT06Z1 - NORDIC1TRANSIT INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCT06Z1.
           05  INCT-REC-TYPE        PIC X(2).
           05  INCT-INCIDENT-NO           PIC X(12).
           05  INCT-TRANSIT-REF           PIC X(10).
           05  INCT-VOYAGE-REF            PIC X(16).
           05  INCT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCT-BROKER-REF            PIC X(14).
           05  INCT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCT-EXPIRY-DATE           PIC 9(8).
           05  INCT-EXPIRY-DATE-R REDEFINES INCT-EXPIRY-DATE.
               10  INCT-YYYY  PIC 9(4).
               10  INCT-MM    PIC 99.
               10  INCT-DD    PIC 99.
           05  INCT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INCT-SETTLEMENT-DATE       PIC 9(8).
           05  INCT-SETTLEMENT-DATE-R REDEFINES INCT-SETTLEMENT-DATE.
               10  INCT-YYYY  PIC 9(4).
               10  INCT-MM    PIC 99.
               10  INCT-DD    PIC 99.
           05  INCT-PRIORITY              PIC S9(9) COMP.
           05  INCT-COUNTRY-CODE          PIC X(2).
           05  INCT-CREATED-TS            PIC X(26).
           05  INCT-FILLER          PIC X(29).
