      * ==================================================================
      * COPYBOOK : PORT04OQ - LEVANT TRANSIT PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORT04OQ.
           05  PORT-REC-TYPE        PIC X(2).
           05  PORT-PORT-NO               PIC X(12).
           05  PORT-TRANSIT-REF           PIC X(12).
           05  PORT-VOYAGE-REF            PIC X(16).
           05  PORT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PORT-CONTACT-EMAIL         PIC X(80).
           05  PORT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PORT-CURRENCY-CODE         PIC X(3).
           05  PORT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORT-PORT-OF-LOADING       PIC X(5).
           05  PORT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORT-PRIORITY              PIC S9(9) COMP.
           05  PORT-SETTLEMENT-DATE       PIC 9(8).
           05  PORT-SETTLEMENT-DATE-R REDEFINES PORT-SETTLEMENT-DATE.
               10  PORT-YYYY  PIC 9(4).
               10  PORT-MM    PIC 99.
               10  PORT-DD    PIC 99.
           05  PORT-BROKER-REF            PIC X(14).
           05  PORT-REMARKS               PIC X(120).
           05  PORT-FILLER          PIC X(18).
