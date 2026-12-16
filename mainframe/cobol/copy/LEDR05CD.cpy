      * ==================================================================
      * COPYBOOK : LEDR05CD - EMEA1REINSURANCE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDR05CD.
           05  LEDR-REC-TYPE        PIC X(2).
           05  LEDR-LEDGER-NO             PIC X(12).
           05  LEDR-REINSURANCE-REF       PIC X(16).
           05  LEDR-CREATED-BY            PIC X(12).
           05  LEDR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LEDR-EXPIRY-DATE           PIC 9(8).
           05  LEDR-EXPIRY-DATE-R REDEFINES LEDR-EXPIRY-DATE.
               10  LEDR-YYYY  PIC 9(4).
               10  LEDR-MM    PIC 99.
               10  LEDR-DD    PIC 99.
           05  LEDR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LEDR-VESSEL-NAME           PIC X(40).
           05  LEDR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDR-SURVEYOR-REF          PIC X(12).
           05  LEDR-BROKER-REF            PIC X(14).
           05  LEDR-CREATED-TS            PIC X(26).
           05  LEDR-REMARKS               PIC X(120).
           05  LEDR-EFFECTIVE-DATE        PIC 9(8).
           05  LEDR-EFFECTIVE-DATE-R REDEFINES LEDR-EFFECTIVE-DATE.
               10  LEDR-YYYY  PIC 9(4).
               10  LEDR-MM    PIC 99.
               10  LEDR-DD    PIC 99.
           05  LEDR-FILLER          PIC X(29).
