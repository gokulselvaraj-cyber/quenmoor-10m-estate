      * ==================================================================
      * COPYBOOK : INCH0791 - IBERIA1HULL INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCH0791.
           05  INCH-REC-TYPE        PIC X(2).
           05  INCH-INCIDENT-NO           PIC X(12).
           05  INCH-HULL-REF              PIC X(10).
           05  INCH-VESSEL-NAME           PIC X(40).
           05  INCH-QUANTITY              PIC S9(9) COMP.
           05  INCH-UPDATED-TS            PIC X(26).
           05  INCH-PRIORITY              PIC S9(9) COMP.
           05  INCH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCH-EFFECTIVE-DATE        PIC 9(8).
           05  INCH-EFFECTIVE-DATE-R REDEFINES INCH-EFFECTIVE-DATE.
               10  INCH-YYYY  PIC 9(4).
               10  INCH-MM    PIC 99.
               10  INCH-DD    PIC 99.
           05  INCH-LINE-COUNT            PIC S9(9) COMP.
           05  INCH-REMARKS               PIC X(120).
           05  INCH-CREATED-BY            PIC X(12).
           05  INCH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCH-FILLER          PIC X(29).
