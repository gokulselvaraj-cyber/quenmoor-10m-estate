      * ==================================================================
      * COPYBOOK : REFF00Q7 - EMEA FLEET REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFF00Q7.
           05  REFF-REC-TYPE        PIC X(2).
           05  REFF-REFERRAL-NO           PIC X(12).
           05  REFF-FLEET-REF             PIC X(10).
           05  REFF-TREATY-REF            PIC X(12).
           05  REFF-COUNTRY-CODE          PIC X(2).
           05  REFF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  REFF-VESSEL-NAME           PIC X(40).
           05  REFF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  REFF-VOYAGE-REF            PIC X(16).
           05  REFF-APPROVED-FLAG         PIC X.
           05  REFF-SURVEYOR-REF          PIC X(12).
           05  REFF-EXPIRY-DATE           PIC 9(8).
           05  REFF-EXPIRY-DATE-R REDEFINES REFF-EXPIRY-DATE.
               10  REFF-YYYY  PIC 9(4).
               10  REFF-MM    PIC 99.
               10  REFF-DD    PIC 99.
           05  REFF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  REFF-FILLER          PIC X(23).
