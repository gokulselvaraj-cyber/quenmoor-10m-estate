      * ==================================================================
      * COPYBOOK : SURM07P4 - IBERIA1MARINE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURM07P4.
           05  SURM-REC-TYPE        PIC X(2).
           05  SURM-SURVEYOR-NO           PIC X(12).
           05  SURM-MARINE-REF            PIC X(10).
           05  SURM-CREATED-BY            PIC X(12).
           05  SURM-SETTLEMENT-DATE       PIC 9(8).
           05  SURM-SETTLEMENT-DATE-R REDEFINES SURM-SETTLEMENT-DATE.
               10  SURM-YYYY  PIC 9(4).
               10  SURM-MM    PIC 99.
               10  SURM-DD    PIC 99.
           05  SURM-REMARKS               PIC X(120).
           05  SURM-APPROVED-FLAG         PIC X.
           05  SURM-BROKER-REF            PIC X(14).
           05  SURM-LINE-COUNT            PIC S9(9) COMP.
           05  SURM-EXPIRY-DATE           PIC 9(8).
           05  SURM-EXPIRY-DATE-R REDEFINES SURM-EXPIRY-DATE.
               10  SURM-YYYY  PIC 9(4).
               10  SURM-MM    PIC 99.
               10  SURM-DD    PIC 99.
           05  SURM-INSURED-NAME          PIC X(60).
           05  SURM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SURM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SURM-SURVEYOR-REF          PIC X(12).
           05  SURM-FILLER          PIC X(32).
