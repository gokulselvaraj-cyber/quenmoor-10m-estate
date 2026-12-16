      * ==================================================================
      * COPYBOOK : LIMM079E - IBERIA1MARINE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMM079E.
           05  LIMM-REC-TYPE        PIC X(2).
           05  LIMM-LIMIT-NO              PIC X(12).
           05  LIMM-MARINE-REF            PIC X(10).
           05  LIMM-LIEN-FLAG             PIC X.
           05  LIMM-COUNTRY-CODE          PIC X(2).
           05  LIMM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LIMM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LIMM-SETTLEMENT-DATE       PIC 9(8).
           05  LIMM-SETTLEMENT-DATE-R REDEFINES LIMM-SETTLEMENT-DATE.
               10  LIMM-YYYY  PIC 9(4).
               10  LIMM-MM    PIC 99.
               10  LIMM-DD    PIC 99.
           05  LIMM-STATUS-CODE           PIC X(3).
           05  LIMM-CURRENCY-CODE         PIC X(3).
           05  LIMM-TREATY-REF            PIC X(12).
           05  LIMM-REMARKS               PIC X(120).
           05  LIMM-EXPIRY-DATE           PIC 9(8).
           05  LIMM-EXPIRY-DATE-R REDEFINES LIMM-EXPIRY-DATE.
               10  LIMM-YYYY  PIC 9(4).
               10  LIMM-MM    PIC 99.
               10  LIMM-DD    PIC 99.
           05  LIMM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMM-FILLER          PIC X(18).
