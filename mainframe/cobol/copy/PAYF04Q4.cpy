      * ==================================================================
      * COPYBOOK : PAYF04Q4 - LEVANT FLEET PAYMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PAYF04Q4.
           05  PAYF-REC-TYPE        PIC X(2).
           05  PAYF-PAYMENT-NO            PIC X(12).
           05  PAYF-FLEET-REF             PIC X(16).
           05  PAYF-CREATED-BY            PIC X(12).
           05  PAYF-INSURED-NAME          PIC X(60).
           05  PAYF-PORT-OF-LOADING       PIC X(5).
           05  PAYF-SURVEYOR-REF          PIC X(12).
           05  PAYF-APPROVED-FLAG         PIC X.
           05  PAYF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PAYF-EXPIRY-DATE           PIC 9(8).
           05  PAYF-EXPIRY-DATE-R REDEFINES PAYF-EXPIRY-DATE.
               10  PAYF-YYYY  PIC 9(4).
               10  PAYF-MM    PIC 99.
               10  PAYF-DD    PIC 99.
           05  PAYF-PORT-OF-DISCHARGE     PIC X(5).
           05  PAYF-PERIL-CODE            PIC X(4).
           05  PAYF-FILLER          PIC X(20).
