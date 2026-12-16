      * ==================================================================
      * COPYBOOK : SHIH00PA - EMEA HULL SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIH00PA.
           05  SHIH-REC-TYPE        PIC X(2).
           05  SHIH-SHIPMENT-NO           PIC X(12).
           05  SHIH-HULL-REF              PIC X(16).
           05  SHIH-LINE-COUNT            PIC S9(9) COMP.
           05  SHIH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SHIH-CURRENCY-CODE         PIC X(3).
           05  SHIH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SHIH-CARGO-CLASS           PIC X(4).
           05  SHIH-PORT-OF-DISCHARGE     PIC X(5).
           05  SHIH-INSURED-NAME          PIC X(60).
           05  SHIH-CONTACT-EMAIL         PIC X(80).
           05  SHIH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SHIH-FILLER          PIC X(38).
