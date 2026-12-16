      * ==================================================================
      * COPYBOOK : REFM070V - NORDIC1MARINE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFM070V.
           05  REFM-REC-TYPE        PIC X(2).
           05  REFM-REFERRAL-NO           PIC X(12).
           05  REFM-MARINE-REF            PIC X(12).
           05  REFM-SURVEYOR-REF          PIC X(12).
           05  REFM-VESSEL-NAME           PIC X(40).
           05  REFM-CONTACT-EMAIL         PIC X(80).
           05  REFM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REFM-CURRENCY-CODE         PIC X(3).
           05  REFM-SETTLEMENT-DATE       PIC 9(8).
           05  REFM-SETTLEMENT-DATE-R REDEFINES REFM-SETTLEMENT-DATE.
               10  REFM-YYYY  PIC 9(4).
               10  REFM-MM    PIC 99.
               10  REFM-DD    PIC 99.
           05  REFM-INSURED-NAME          PIC X(60).
           05  REFM-PRIORITY              PIC S9(9) COMP.
           05  REFM-APPROVED-FLAG         PIC X.
           05  REFM-VOYAGE-REF            PIC X(16).
           05  REFM-CREATED-TS            PIC X(26).
           05  REFM-FILLER          PIC X(23).
