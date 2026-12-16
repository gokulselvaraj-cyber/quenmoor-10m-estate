      * ==================================================================
      * COPYBOOK : VESM01Q1 - AMER MARINE VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESM01Q1.
           05  VESM-REC-TYPE        PIC X(2).
           05  VESM-VESSEL-NO             PIC X(12).
           05  VESM-MARINE-REF            PIC X(10).
           05  VESM-BROKER-REF            PIC X(14).
           05  VESM-CREATED-BY            PIC X(12).
           05  VESM-QUANTITY              PIC S9(9) COMP.
           05  VESM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VESM-EXPIRY-DATE           PIC 9(8).
           05  VESM-EXPIRY-DATE-R REDEFINES VESM-EXPIRY-DATE.
               10  VESM-YYYY  PIC 9(4).
               10  VESM-MM    PIC 99.
               10  VESM-DD    PIC 99.
           05  VESM-SETTLEMENT-DATE       PIC 9(8).
           05  VESM-SETTLEMENT-DATE-R REDEFINES VESM-SETTLEMENT-DATE.
               10  VESM-YYYY  PIC 9(4).
               10  VESM-MM    PIC 99.
               10  VESM-DD    PIC 99.
           05  VESM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESM-REMARKS               PIC X(120).
           05  VESM-CONTACT-EMAIL         PIC X(80).
           05  VESM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VESM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VESM-FILLER          PIC X(17).
