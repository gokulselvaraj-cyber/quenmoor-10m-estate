      * ==================================================================
      * COPYBOOK : TARB07FH - IBERIA1BROKER TARIFF RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TARB07FH.
           05  TARB-REC-TYPE        PIC X(2).
           05  TARB-TARIFF-NO             PIC X(12).
           05  TARB-BROKER-REF            PIC X(12).
           05  TARB-CURRENCY-CODE         PIC X(3).
           05  TARB-PRIORITY              PIC S9(9) COMP.
           05  TARB-EXPIRY-DATE           PIC 9(8).
           05  TARB-EXPIRY-DATE-R REDEFINES TARB-EXPIRY-DATE.
               10  TARB-YYYY  PIC 9(4).
               10  TARB-MM    PIC 99.
               10  TARB-DD    PIC 99.
           05  TARB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TARB-VESSEL-NAME           PIC X(40).
           05  TARB-REMARKS               PIC X(120).
           05  TARB-VOYAGE-REF            PIC X(16).
           05  TARB-TREATY-REF            PIC X(12).
           05  TARB-FILLER          PIC X(21).
