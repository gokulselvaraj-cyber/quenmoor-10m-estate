      * ==================================================================
      * COPYBOOK : REFT0297 - NORDIC TRANSIT REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFT0297.
           05  REFT-REC-TYPE        PIC X(2).
           05  REFT-REFERRAL-NO           PIC X(12).
           05  REFT-TRANSIT-REF           PIC X(12).
           05  REFT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFT-PRIORITY              PIC S9(9) COMP.
           05  REFT-LIEN-FLAG             PIC X.
           05  REFT-CANCELLED-FLAG        PIC X.
           05  REFT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFT-REMARKS               PIC X(120).
           05  REFT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFT-STATUS-CODE           PIC X(3).
           05  REFT-CONTACT-EMAIL         PIC X(80).
           05  REFT-PORT-OF-LOADING       PIC X(5).
           05  REFT-INSURED-NAME          PIC X(60).
           05  REFT-CURRENCY-CODE         PIC X(3).
           05  REFT-FILLER          PIC X(35).
