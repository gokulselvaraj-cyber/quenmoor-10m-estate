      * ==================================================================
      * COPYBOOK : INCH04H1 - LEVANT HULL INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCH04H1.
           05  INCH-REC-TYPE        PIC X(2).
           05  INCH-INCIDENT-NO           PIC X(12).
           05  INCH-HULL-REF              PIC X(12).
           05  INCH-CREATED-BY            PIC X(12).
           05  INCH-STATUS-CODE           PIC X(3).
           05  INCH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCH-EXPIRY-DATE           PIC 9(8).
           05  INCH-EXPIRY-DATE-R REDEFINES INCH-EXPIRY-DATE.
               10  INCH-YYYY  PIC 9(4).
               10  INCH-MM    PIC 99.
               10  INCH-DD    PIC 99.
           05  INCH-QUANTITY              PIC S9(9) COMP.
           05  INCH-LINE-COUNT            PIC S9(9) COMP.
           05  INCH-SETTLEMENT-DATE       PIC 9(8).
           05  INCH-SETTLEMENT-DATE-R REDEFINES INCH-SETTLEMENT-DATE.
               10  INCH-YYYY  PIC 9(4).
               10  INCH-MM    PIC 99.
               10  INCH-DD    PIC 99.
           05  INCH-FILLER          PIC X(29).
