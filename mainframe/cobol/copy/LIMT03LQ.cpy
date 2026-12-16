      * ==================================================================
      * COPYBOOK : LIMT03LQ - GULF TRANSIT LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMT03LQ.
           05  LIMT-REC-TYPE        PIC X(2).
           05  LIMT-LIMIT-NO              PIC X(12).
           05  LIMT-TRANSIT-REF           PIC X(12).
           05  LIMT-CURRENCY-CODE         PIC X(3).
           05  LIMT-CREATED-TS            PIC X(26).
           05  LIMT-VOYAGE-REF            PIC X(16).
           05  LIMT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LIMT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LIMT-QUANTITY              PIC S9(9) COMP.
           05  LIMT-CREATED-BY            PIC X(12).
           05  LIMT-PORT-OF-LOADING       PIC X(5).
           05  LIMT-INSURED-NAME          PIC X(60).
           05  LIMT-REMARKS               PIC X(120).
           05  LIMT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMT-FILLER          PIC X(30).
