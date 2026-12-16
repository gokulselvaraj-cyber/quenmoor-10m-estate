      * ==================================================================
      * COPYBOOK : REFF0567 - EMEA1FLEET REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFF0567.
           05  REFF-REC-TYPE        PIC X(2).
           05  REFF-REFERRAL-NO           PIC X(12).
           05  REFF-FLEET-REF             PIC X(16).
           05  REFF-QUANTITY              PIC S9(9) COMP.
           05  REFF-UPDATED-TS            PIC X(26).
           05  REFF-CREATED-TS            PIC X(26).
           05  REFF-INSURED-NAME          PIC X(60).
           05  REFF-TREATY-REF            PIC X(12).
           05  REFF-CONTACT-EMAIL         PIC X(80).
           05  REFF-PORT-OF-DISCHARGE     PIC X(5).
           05  REFF-VOYAGE-REF            PIC X(16).
           05  REFF-CARGO-CLASS           PIC X(4).
           05  REFF-LIEN-FLAG             PIC X.
           05  REFF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REFF-CREATED-BY            PIC X(12).
           05  REFF-FILLER          PIC X(23).
