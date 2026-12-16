      * ==================================================================
      * COPYBOOK : REFF07E7 - IBERIA1FLEET REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFF07E7.
           05  REFF-REC-TYPE        PIC X(2).
           05  REFF-REFERRAL-NO           PIC X(12).
           05  REFF-FLEET-REF             PIC X(10).
           05  REFF-BROKER-REF            PIC X(14).
           05  REFF-CANCELLED-FLAG        PIC X.
           05  REFF-UPDATED-TS            PIC X(26).
           05  REFF-CONTACT-EMAIL         PIC X(80).
           05  REFF-COUNTRY-CODE          PIC X(2).
           05  REFF-CREATED-BY            PIC X(12).
           05  REFF-CARGO-CLASS           PIC X(4).
           05  REFF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  REFF-SURVEYOR-REF          PIC X(12).
           05  REFF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  REFF-FILLER          PIC X(23).
