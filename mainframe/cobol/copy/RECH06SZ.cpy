      * ==================================================================
      * COPYBOOK : RECH06SZ - NORDIC1HULL RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECH06SZ.
           05  RECH-REC-TYPE        PIC X(2).
           05  RECH-RECONCILIATION-NO     PIC X(12).
           05  RECH-HULL-REF              PIC X(16).
           05  RECH-CREATED-TS            PIC X(26).
           05  RECH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECH-LINE-COUNT            PIC S9(9) COMP.
           05  RECH-EXPIRY-DATE           PIC 9(8).
           05  RECH-EXPIRY-DATE-R REDEFINES RECH-EXPIRY-DATE.
               10  RECH-YYYY  PIC 9(4).
               10  RECH-MM    PIC 99.
               10  RECH-DD    PIC 99.
           05  RECH-VESSEL-NAME           PIC X(40).
           05  RECH-PERIL-CODE            PIC X(4).
           05  RECH-SURVEYOR-REF          PIC X(12).
           05  RECH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECH-FILLER          PIC X(27).
