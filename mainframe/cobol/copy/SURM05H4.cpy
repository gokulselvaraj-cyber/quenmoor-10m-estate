      * ==================================================================
      * COPYBOOK : SURM05H4 - EMEA1MARINE SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURM05H4.
           05  SURM-REC-TYPE        PIC X(2).
           05  SURM-SURVEYOR-NO           PIC X(12).
           05  SURM-MARINE-REF            PIC X(16).
           05  SURM-UPDATED-TS            PIC X(26).
           05  SURM-SURVEYOR-REF          PIC X(12).
           05  SURM-SETTLEMENT-DATE       PIC 9(8).
           05  SURM-SETTLEMENT-DATE-R REDEFINES SURM-SETTLEMENT-DATE.
               10  SURM-YYYY  PIC 9(4).
               10  SURM-MM    PIC 99.
               10  SURM-DD    PIC 99.
           05  SURM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SURM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SURM-LIEN-FLAG             PIC X.
           05  SURM-PRIORITY              PIC S9(9) COMP.
           05  SURM-CANCELLED-FLAG        PIC X.
           05  SURM-APPROVED-FLAG         PIC X.
           05  SURM-VESSEL-NAME           PIC X(40).
           05  SURM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SURM-FILLER          PIC X(32).
