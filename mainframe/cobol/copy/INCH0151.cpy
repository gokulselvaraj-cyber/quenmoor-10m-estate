      * ==================================================================
      * COPYBOOK : INCH0151 - APAC HULL INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCH0151.
           05  INCH-REC-TYPE        PIC X(2).
           05  INCH-INCIDENT-NO           PIC X(12).
           05  INCH-HULL-REF              PIC X(12).
           05  INCH-CONTACT-EMAIL         PIC X(80).
           05  INCH-CREATED-TS            PIC X(26).
           05  INCH-VESSEL-NAME           PIC X(40).
           05  INCH-PORT-OF-LOADING       PIC X(5).
           05  INCH-STATUS-CODE           PIC X(3).
           05  INCH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCH-PRIORITY              PIC S9(9) COMP.
           05  INCH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCH-SURVEYOR-REF          PIC X(12).
           05  INCH-FILLER          PIC X(29).
