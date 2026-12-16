      * ==================================================================
      * COPYBOOK : SETT07FR - IBERIA1TRANSIT SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETT07FR.
           05  SETT-REC-TYPE        PIC X(2).
           05  SETT-SETTLEMENT-NO         PIC X(12).
           05  SETT-TRANSIT-REF           PIC X(12).
           05  SETT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETT-PORT-OF-DISCHARGE     PIC X(5).
           05  SETT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SETT-QUANTITY              PIC S9(9) COMP.
           05  SETT-VOYAGE-REF            PIC X(16).
           05  SETT-CONTACT-EMAIL         PIC X(80).
           05  SETT-EFFECTIVE-DATE        PIC 9(8).
           05  SETT-EFFECTIVE-DATE-R REDEFINES SETT-EFFECTIVE-DATE.
               10  SETT-YYYY  PIC 9(4).
               10  SETT-MM    PIC 99.
               10  SETT-DD    PIC 99.
           05  SETT-REMARKS               PIC X(120).
           05  SETT-COUNTRY-CODE          PIC X(2).
           05  SETT-FILLER          PIC X(31).
