      * ==================================================================
      * COPYBOOK : INCH02T1 - IBERIA HULL INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCH02T1.
           05  INCH-REC-TYPE        PIC X(2).
           05  INCH-INCIDENT-NO           PIC X(12).
           05  INCH-HULL-REF              PIC X(10).
           05  INCH-PORT-OF-DISCHARGE     PIC X(5).
           05  INCH-PORT-OF-LOADING       PIC X(5).
           05  INCH-QUANTITY              PIC S9(9) COMP.
           05  INCH-COUNTRY-CODE          PIC X(2).
           05  INCH-CURRENCY-CODE         PIC X(3).
           05  INCH-SURVEYOR-REF          PIC X(12).
           05  INCH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCH-PERIL-CODE            PIC X(4).
           05  INCH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INCH-UPDATED-TS            PIC X(26).
           05  INCH-FILLER          PIC X(29).
