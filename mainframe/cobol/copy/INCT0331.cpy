      * ==================================================================
      * COPYBOOK : INCT0331 - IBERIA TRANSIT INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCT0331.
           05  INCT-REC-TYPE        PIC X(2).
           05  INCT-INCIDENT-NO           PIC X(12).
           05  INCT-TRANSIT-REF           PIC X(10).
           05  INCT-EXPIRY-DATE           PIC 9(8).
           05  INCT-EXPIRY-DATE-R REDEFINES INCT-EXPIRY-DATE.
               10  INCT-YYYY  PIC 9(4).
               10  INCT-MM    PIC 99.
               10  INCT-DD    PIC 99.
           05  INCT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCT-UPDATED-TS            PIC X(26).
           05  INCT-SETTLEMENT-DATE       PIC 9(8).
           05  INCT-SETTLEMENT-DATE-R REDEFINES INCT-SETTLEMENT-DATE.
               10  INCT-YYYY  PIC 9(4).
               10  INCT-MM    PIC 99.
               10  INCT-DD    PIC 99.
           05  INCT-LINE-COUNT            PIC S9(9) COMP.
           05  INCT-VOYAGE-REF            PIC X(16).
           05  INCT-CREATED-BY            PIC X(12).
           05  INCT-TREATY-REF            PIC X(12).
           05  INCT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INCT-FILLER          PIC X(29).
