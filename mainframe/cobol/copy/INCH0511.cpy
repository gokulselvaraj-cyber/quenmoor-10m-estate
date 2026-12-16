      * ==================================================================
      * COPYBOOK : INCH0511 - EMEA1HULL INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCH0511.
           05  INCH-REC-TYPE        PIC X(2).
           05  INCH-INCIDENT-NO           PIC X(12).
           05  INCH-HULL-REF              PIC X(10).
           05  INCH-PRIORITY              PIC S9(9) COMP.
           05  INCH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCH-VESSEL-NAME           PIC X(40).
           05  INCH-INSURED-NAME          PIC X(60).
           05  INCH-PERIL-CODE            PIC X(4).
           05  INCH-SURVEYOR-REF          PIC X(12).
           05  INCH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCH-FILLER          PIC X(29).
