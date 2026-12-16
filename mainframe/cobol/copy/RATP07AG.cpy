      * ==================================================================
      * COPYBOOK : RATP07AG - IBERIA1PROJECT RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATP07AG.
           05  RATP-REC-TYPE        PIC X(2).
           05  RATP-RATE-NO               PIC X(12).
           05  RATP-PROJECT-REF           PIC X(10).
           05  RATP-BROKER-REF            PIC X(14).
           05  RATP-VOYAGE-REF            PIC X(16).
           05  RATP-QUANTITY              PIC S9(9) COMP.
           05  RATP-COUNTRY-CODE          PIC X(2).
           05  RATP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RATP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RATP-VESSEL-NAME           PIC X(40).
           05  RATP-FILLER          PIC X(32).
