      * ==================================================================
      * COPYBOOK : VESO05H1 - EMEA1OFFSHORE VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESO05H1.
           05  VESO-REC-TYPE        PIC X(2).
           05  VESO-VESSEL-NO             PIC X(12).
           05  VESO-OFFSHORE-REF          PIC X(16).
           05  VESO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VESO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VESO-INSURED-NAME          PIC X(60).
           05  VESO-PERIL-CODE            PIC X(4).
           05  VESO-SURVEYOR-REF          PIC X(12).
           05  VESO-SETTLEMENT-DATE       PIC 9(8).
           05  VESO-SETTLEMENT-DATE-R REDEFINES VESO-SETTLEMENT-DATE.
               10  VESO-YYYY  PIC 9(4).
               10  VESO-MM    PIC 99.
               10  VESO-DD    PIC 99.
           05  VESO-PORT-OF-LOADING       PIC X(5).
           05  VESO-EXPIRY-DATE           PIC 9(8).
           05  VESO-EXPIRY-DATE-R REDEFINES VESO-EXPIRY-DATE.
               10  VESO-YYYY  PIC 9(4).
               10  VESO-MM    PIC 99.
               10  VESO-DD    PIC 99.
           05  VESO-BROKER-REF            PIC X(14).
           05  VESO-UPDATED-TS            PIC X(26).
           05  VESO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VESO-FILLER          PIC X(29).
