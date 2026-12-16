      * ==================================================================
      * COPYBOOK : REFM07KV - IBERIA1MARINE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFM07KV.
           05  REFM-REC-TYPE        PIC X(2).
           05  REFM-REFERRAL-NO           PIC X(12).
           05  REFM-MARINE-REF            PIC X(16).
           05  REFM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFM-REMARKS               PIC X(120).
           05  REFM-CREATED-TS            PIC X(26).
           05  REFM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  REFM-INSURED-NAME          PIC X(60).
           05  REFM-BROKER-REF            PIC X(14).
           05  REFM-VESSEL-NAME           PIC X(40).
           05  REFM-EXPIRY-DATE           PIC 9(8).
           05  REFM-EXPIRY-DATE-R REDEFINES REFM-EXPIRY-DATE.
               10  REFM-YYYY  PIC 9(4).
               10  REFM-MM    PIC 99.
               10  REFM-DD    PIC 99.
           05  REFM-CONTACT-EMAIL         PIC X(80).
           05  REFM-COUNTRY-CODE          PIC X(2).
           05  REFM-LINE-COUNT            PIC S9(9) COMP.
           05  REFM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  REFM-FILLER          PIC X(23).
