      * ==================================================================
      * COPYBOOK : RECH01SZ - AMER HULL RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECH01SZ.
           05  RECH-REC-TYPE        PIC X(2).
           05  RECH-RECONCILIATION-NO     PIC X(12).
           05  RECH-HULL-REF              PIC X(16).
           05  RECH-CREATED-BY            PIC X(12).
           05  RECH-QUANTITY              PIC S9(9) COMP.
           05  RECH-CARGO-CLASS           PIC X(4).
           05  RECH-APPROVED-FLAG         PIC X.
           05  RECH-LINE-COUNT            PIC S9(9) COMP.
           05  RECH-EXPIRY-DATE           PIC 9(8).
           05  RECH-EXPIRY-DATE-R REDEFINES RECH-EXPIRY-DATE.
               10  RECH-YYYY  PIC 9(4).
               10  RECH-MM    PIC 99.
               10  RECH-DD    PIC 99.
           05  RECH-BROKER-REF            PIC X(14).
           05  RECH-FILLER          PIC X(27).
