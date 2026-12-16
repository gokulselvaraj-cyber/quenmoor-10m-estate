      * ==================================================================
      * COPYBOOK : TREP0378 - IBERIA PROJECT TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREP0378.
           05  TREP-REC-TYPE        PIC X(2).
           05  TREP-TREATY-NO             PIC X(12).
           05  TREP-PROJECT-REF           PIC X(10).
           05  TREP-PORT-OF-DISCHARGE     PIC X(5).
           05  TREP-UPDATED-TS            PIC X(26).
           05  TREP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TREP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TREP-BROKER-REF            PIC X(14).
           05  TREP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREP-QUANTITY              PIC S9(9) COMP.
           05  TREP-CREATED-BY            PIC X(12).
           05  TREP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TREP-REMARKS               PIC X(120).
           05  TREP-EXPIRY-DATE           PIC 9(8).
           05  TREP-EXPIRY-DATE-R REDEFINES TREP-EXPIRY-DATE.
               10  TREP-YYYY  PIC 9(4).
               10  TREP-MM    PIC 99.
               10  TREP-DD    PIC 99.
           05  TREP-CURRENCY-CODE         PIC X(3).
           05  TREP-FILLER          PIC X(36).
