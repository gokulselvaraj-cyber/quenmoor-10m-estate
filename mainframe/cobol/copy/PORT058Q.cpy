      * ==================================================================
      * COPYBOOK : PORT058Q - EMEA1TRANSIT PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORT058Q.
           05  PORT-REC-TYPE        PIC X(2).
           05  PORT-PORT-NO               PIC X(12).
           05  PORT-TRANSIT-REF           PIC X(10).
           05  PORT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORT-QUANTITY              PIC S9(9) COMP.
           05  PORT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PORT-PORT-OF-LOADING       PIC X(5).
           05  PORT-LINE-COUNT            PIC S9(9) COMP.
           05  PORT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PORT-PORT-OF-DISCHARGE     PIC X(5).
           05  PORT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORT-SETTLEMENT-DATE       PIC 9(8).
           05  PORT-SETTLEMENT-DATE-R REDEFINES PORT-SETTLEMENT-DATE.
               10  PORT-YYYY  PIC 9(4).
               10  PORT-MM    PIC 99.
               10  PORT-DD    PIC 99.
           05  PORT-CURRENCY-CODE         PIC X(3).
           05  PORT-FILLER          PIC X(18).
