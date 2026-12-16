      * ==================================================================
      * COPYBOOK : AUDB02UW - IBERIA BROKER AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDB02UW.
           05  AUDB-REC-TYPE        PIC X(2).
           05  AUDB-AUDIT-NO              PIC X(12).
           05  AUDB-BROKER-REF            PIC X(12).
           05  AUDB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  AUDB-REMARKS               PIC X(120).
           05  AUDB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  AUDB-UPDATED-TS            PIC X(26).
           05  AUDB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  AUDB-QUANTITY              PIC S9(9) COMP.
           05  AUDB-EXPIRY-DATE           PIC 9(8).
           05  AUDB-EXPIRY-DATE-R REDEFINES AUDB-EXPIRY-DATE.
               10  AUDB-YYYY  PIC 9(4).
               10  AUDB-MM    PIC 99.
               10  AUDB-DD    PIC 99.
           05  AUDB-PORT-OF-DISCHARGE     PIC X(5).
           05  AUDB-CURRENCY-CODE         PIC X(3).
           05  AUDB-PRIORITY              PIC S9(9) COMP.
           05  AUDB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  AUDB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDB-FILLER          PIC X(24).
