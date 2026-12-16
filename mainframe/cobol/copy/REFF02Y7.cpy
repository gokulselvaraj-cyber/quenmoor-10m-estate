      * ==================================================================
      * COPYBOOK : REFF02Y7 - IBERIA FLEET REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFF02Y7.
           05  REFF-REC-TYPE        PIC X(2).
           05  REFF-REFERRAL-NO           PIC X(12).
           05  REFF-FLEET-REF             PIC X(16).
           05  REFF-UPDATED-TS            PIC X(26).
           05  REFF-LIEN-FLAG             PIC X.
           05  REFF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  REFF-STATUS-CODE           PIC X(3).
           05  REFF-CREATED-TS            PIC X(26).
           05  REFF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFF-CONTACT-EMAIL         PIC X(80).
           05  REFF-CREATED-BY            PIC X(12).
           05  REFF-SURVEYOR-REF          PIC X(12).
           05  REFF-TREATY-REF            PIC X(12).
           05  REFF-BROKER-REF            PIC X(14).
           05  REFF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFF-FILLER          PIC X(23).
