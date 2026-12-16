      * ==================================================================
      * COPYBOOK : REFB07CJ - IBERIA1BROKER REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFB07CJ.
           05  REFB-REC-TYPE        PIC X(2).
           05  REFB-REFERRAL-NO           PIC X(12).
           05  REFB-BROKER-REF            PIC X(16).
           05  REFB-CONTACT-EMAIL         PIC X(80).
           05  REFB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  REFB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFB-PERIL-CODE            PIC X(4).
           05  REFB-CREATED-BY            PIC X(12).
           05  REFB-CARGO-CLASS           PIC X(4).
           05  REFB-PRIORITY              PIC S9(9) COMP.
           05  REFB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  REFB-COUNTRY-CODE          PIC X(2).
           05  REFB-FILLER          PIC X(35).
