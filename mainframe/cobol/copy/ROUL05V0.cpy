      * ==================================================================
      * COPYBOOK : ROUL05V0 - APAC1LIABILITY ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUL05V0.
           05  ROUL-REC-TYPE        PIC X(2).
           05  ROUL-ROUTE-NO              PIC X(12).
           05  ROUL-LIABILITY-REF         PIC X(10).
           05  ROUL-CREATED-BY            PIC X(12).
           05  ROUL-VOYAGE-REF            PIC X(16).
           05  ROUL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUL-BROKER-REF            PIC X(14).
           05  ROUL-EXPIRY-DATE           PIC 9(8).
           05  ROUL-EXPIRY-DATE-R REDEFINES ROUL-EXPIRY-DATE.
               10  ROUL-YYYY  PIC 9(4).
               10  ROUL-MM    PIC 99.
               10  ROUL-DD    PIC 99.
           05  ROUL-QUANTITY              PIC S9(9) COMP.
           05  ROUL-REMARKS               PIC X(120).
           05  ROUL-VESSEL-NAME           PIC X(40).
           05  ROUL-FILLER          PIC X(28).
