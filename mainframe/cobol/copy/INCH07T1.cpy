      * ==================================================================
      * COPYBOOK : INCH07T1 - GULF1HULL INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCH07T1.
           05  INCH-REC-TYPE        PIC X(2).
           05  INCH-INCIDENT-NO           PIC X(12).
           05  INCH-HULL-REF              PIC X(16).
           05  INCH-QUANTITY              PIC S9(9) COMP.
           05  INCH-VOYAGE-REF            PIC X(16).
           05  INCH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCH-STATUS-CODE           PIC X(3).
           05  INCH-REMARKS               PIC X(120).
           05  INCH-INSURED-NAME          PIC X(60).
           05  INCH-PRIORITY              PIC S9(9) COMP.
           05  INCH-SETTLEMENT-DATE       PIC 9(8).
           05  INCH-SETTLEMENT-DATE-R REDEFINES INCH-SETTLEMENT-DATE.
               10  INCH-YYYY  PIC 9(4).
               10  INCH-MM    PIC 99.
               10  INCH-DD    PIC 99.
           05  INCH-CANCELLED-FLAG        PIC X.
           05  INCH-FILLER          PIC X(29).
