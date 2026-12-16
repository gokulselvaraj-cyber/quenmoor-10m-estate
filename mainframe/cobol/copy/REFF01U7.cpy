      * ==================================================================
      * COPYBOOK : REFF01U7 - AMER FLEET REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFF01U7.
           05  REFF-REC-TYPE        PIC X(2).
           05  REFF-REFERRAL-NO           PIC X(12).
           05  REFF-FLEET-REF             PIC X(16).
           05  REFF-UPDATED-TS            PIC X(26).
           05  REFF-CREATED-BY            PIC X(12).
           05  REFF-VOYAGE-REF            PIC X(16).
           05  REFF-CANCELLED-FLAG        PIC X.
           05  REFF-CURRENCY-CODE         PIC X(3).
           05  REFF-PERIL-CODE            PIC X(4).
           05  REFF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REFF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFF-CONTACT-EMAIL         PIC X(80).
           05  REFF-FILLER          PIC X(23).
