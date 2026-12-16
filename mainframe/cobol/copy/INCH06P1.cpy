      * ==================================================================
      * COPYBOOK : INCH06P1 - NORDIC1HULL INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCH06P1.
           05  INCH-REC-TYPE        PIC X(2).
           05  INCH-INCIDENT-NO           PIC X(12).
           05  INCH-HULL-REF              PIC X(12).
           05  INCH-VOYAGE-REF            PIC X(16).
           05  INCH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INCH-CREATED-BY            PIC X(12).
           05  INCH-INSURED-NAME          PIC X(60).
           05  INCH-SURVEYOR-REF          PIC X(12).
           05  INCH-QUANTITY              PIC S9(9) COMP.
           05  INCH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCH-CREATED-TS            PIC X(26).
           05  INCH-CURRENCY-CODE         PIC X(3).
           05  INCH-EXPIRY-DATE           PIC 9(8).
           05  INCH-EXPIRY-DATE-R REDEFINES INCH-EXPIRY-DATE.
               10  INCH-YYYY  PIC 9(4).
               10  INCH-MM    PIC 99.
               10  INCH-DD    PIC 99.
           05  INCH-FILLER          PIC X(29).
