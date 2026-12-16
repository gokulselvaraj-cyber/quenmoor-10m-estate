      * ==================================================================
      * COPYBOOK : INCH0651 - AMER1HULL INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCH0651.
           05  INCH-REC-TYPE        PIC X(2).
           05  INCH-INCIDENT-NO           PIC X(12).
           05  INCH-HULL-REF              PIC X(16).
           05  INCH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INCH-APPROVED-FLAG         PIC X.
           05  INCH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCH-CONTACT-EMAIL         PIC X(80).
           05  INCH-VOYAGE-REF            PIC X(16).
           05  INCH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCH-BROKER-REF            PIC X(14).
           05  INCH-INSURED-NAME          PIC X(60).
           05  INCH-FILLER          PIC X(29).
