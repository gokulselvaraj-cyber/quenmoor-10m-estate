      * ==================================================================
      * COPYBOOK : RECH00OZ - EMEA HULL RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECH00OZ.
           05  RECH-REC-TYPE        PIC X(2).
           05  RECH-RECONCILIATION-NO     PIC X(12).
           05  RECH-HULL-REF              PIC X(16).
           05  RECH-QUANTITY              PIC S9(9) COMP.
           05  RECH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECH-EXPIRY-DATE           PIC 9(8).
           05  RECH-EXPIRY-DATE-R REDEFINES RECH-EXPIRY-DATE.
               10  RECH-YYYY  PIC 9(4).
               10  RECH-MM    PIC 99.
               10  RECH-DD    PIC 99.
           05  RECH-REMARKS               PIC X(120).
           05  RECH-CONTACT-EMAIL         PIC X(80).
           05  RECH-PERIL-CODE            PIC X(4).
           05  RECH-SURVEYOR-REF          PIC X(12).
           05  RECH-COUNTRY-CODE          PIC X(2).
           05  RECH-PORT-OF-DISCHARGE     PIC X(5).
           05  RECH-SETTLEMENT-DATE       PIC 9(8).
           05  RECH-SETTLEMENT-DATE-R REDEFINES RECH-SETTLEMENT-DATE.
               10  RECH-YYYY  PIC 9(4).
               10  RECH-MM    PIC 99.
               10  RECH-DD    PIC 99.
           05  RECH-LIEN-FLAG             PIC X.
           05  RECH-FILLER          PIC X(27).
