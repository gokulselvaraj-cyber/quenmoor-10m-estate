      * ==================================================================
      * COPYBOOK : PORT044Q - BALTIC TRANSIT PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORT044Q.
           05  PORT-REC-TYPE        PIC X(2).
           05  PORT-PORT-NO               PIC X(12).
           05  PORT-TRANSIT-REF           PIC X(16).
           05  PORT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PORT-INSURED-NAME          PIC X(60).
           05  PORT-PORT-OF-LOADING       PIC X(5).
           05  PORT-STATUS-CODE           PIC X(3).
           05  PORT-CONTACT-EMAIL         PIC X(80).
           05  PORT-CREATED-BY            PIC X(12).
           05  PORT-PORT-OF-DISCHARGE     PIC X(5).
           05  PORT-EXPIRY-DATE           PIC 9(8).
           05  PORT-EXPIRY-DATE-R REDEFINES PORT-EXPIRY-DATE.
               10  PORT-YYYY  PIC 9(4).
               10  PORT-MM    PIC 99.
               10  PORT-DD    PIC 99.
           05  PORT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PORT-LINE-COUNT            PIC S9(9) COMP.
           05  PORT-FILLER          PIC X(18).
