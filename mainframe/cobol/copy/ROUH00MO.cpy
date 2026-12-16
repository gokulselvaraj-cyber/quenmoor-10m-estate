      * ==================================================================
      * COPYBOOK : ROUH00MO - EMEA HULL ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUH00MO.
           05  ROUH-REC-TYPE        PIC X(2).
           05  ROUH-ROUTE-NO              PIC X(12).
           05  ROUH-HULL-REF              PIC X(10).
           05  ROUH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ROUH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ROUH-REMARKS               PIC X(120).
           05  ROUH-COUNTRY-CODE          PIC X(2).
           05  ROUH-INSURED-NAME          PIC X(60).
           05  ROUH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ROUH-LINE-COUNT            PIC S9(9) COMP.
           05  ROUH-PRIORITY              PIC S9(9) COMP.
           05  ROUH-CURRENCY-CODE         PIC X(3).
           05  ROUH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ROUH-PORT-OF-DISCHARGE     PIC X(5).
           05  ROUH-CONTACT-EMAIL         PIC X(80).
           05  ROUH-FILLER          PIC X(16).
