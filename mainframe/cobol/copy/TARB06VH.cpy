      * ==================================================================
      * COPYBOOK : TARB06VH - NORDIC1BROKER TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARB06VH.
           05  TARB-REC-TYPE        PIC X(2).
           05  TARB-TARIFF-NO             PIC X(12).
           05  TARB-BROKER-REF            PIC X(12).
           05  TARB-EFFECTIVE-DATE        PIC 9(8).
           05  TARB-EFFECTIVE-DATE-R REDEFINES TARB-EFFECTIVE-DATE.
               10  TARB-YYYY  PIC 9(4).
               10  TARB-MM    PIC 99.
               10  TARB-DD    PIC 99.
           05  TARB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TARB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARB-STATUS-CODE           PIC X(3).
           05  TARB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TARB-LINE-COUNT            PIC S9(9) COMP.
           05  TARB-CREATED-TS            PIC X(26).
           05  TARB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TARB-EXPIRY-DATE           PIC 9(8).
           05  TARB-EXPIRY-DATE-R REDEFINES TARB-EXPIRY-DATE.
               10  TARB-YYYY  PIC 9(4).
               10  TARB-MM    PIC 99.
               10  TARB-DD    PIC 99.
           05  TARB-INSURED-NAME          PIC X(60).
           05  TARB-CREATED-BY            PIC X(12).
           05  TARB-FILLER          PIC X(21).
