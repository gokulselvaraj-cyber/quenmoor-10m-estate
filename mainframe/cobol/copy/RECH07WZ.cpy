      * ==================================================================
      * COPYBOOK : RECH07WZ - GULF1HULL RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECH07WZ.
           05  RECH-REC-TYPE        PIC X(2).
           05  RECH-RECONCILIATION-NO     PIC X(12).
           05  RECH-HULL-REF              PIC X(12).
           05  RECH-UPDATED-TS            PIC X(26).
           05  RECH-LIEN-FLAG             PIC X.
           05  RECH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECH-REMARKS               PIC X(120).
           05  RECH-EXPIRY-DATE           PIC 9(8).
           05  RECH-EXPIRY-DATE-R REDEFINES RECH-EXPIRY-DATE.
               10  RECH-YYYY  PIC 9(4).
               10  RECH-MM    PIC 99.
               10  RECH-DD    PIC 99.
           05  RECH-APPROVED-FLAG         PIC X.
           05  RECH-VESSEL-NAME           PIC X(40).
           05  RECH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECH-CANCELLED-FLAG        PIC X.
           05  RECH-BROKER-REF            PIC X(14).
           05  RECH-COUNTRY-CODE          PIC X(2).
           05  RECH-FILLER          PIC X(27).
