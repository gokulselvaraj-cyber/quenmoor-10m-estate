      * ==================================================================
      * COPYBOOK : INVH04WR - LEVANT HULL INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVH04WR.
           05  INVH-REC-TYPE        PIC X(2).
           05  INVH-INVOICE-NO            PIC X(12).
           05  INVH-HULL-REF              PIC X(12).
           05  INVH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INVH-QUANTITY              PIC S9(9) COMP.
           05  INVH-SURVEYOR-REF          PIC X(12).
           05  INVH-PERIL-CODE            PIC X(4).
           05  INVH-LIEN-FLAG             PIC X.
           05  INVH-EFFECTIVE-DATE        PIC 9(8).
           05  INVH-EFFECTIVE-DATE-R REDEFINES INVH-EFFECTIVE-DATE.
               10  INVH-YYYY  PIC 9(4).
               10  INVH-MM    PIC 99.
               10  INVH-DD    PIC 99.
           05  INVH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INVH-CURRENCY-CODE         PIC X(3).
           05  INVH-UPDATED-TS            PIC X(26).
           05  INVH-STATUS-CODE           PIC X(3).
           05  INVH-INSURED-NAME          PIC X(60).
           05  INVH-VESSEL-NAME           PIC X(40).
           05  INVH-FILLER          PIC X(19).
