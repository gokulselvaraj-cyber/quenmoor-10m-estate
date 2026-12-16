      * ==================================================================
      * COPYBOOK : REFT01P7 - AMER TRANSIT REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFT01P7.
           05  REFT-REC-TYPE        PIC X(2).
           05  REFT-REFERRAL-NO           PIC X(12).
           05  REFT-TRANSIT-REF           PIC X(12).
           05  REFT-PRIORITY              PIC S9(9) COMP.
           05  REFT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  REFT-VESSEL-NAME           PIC X(40).
           05  REFT-REMARKS               PIC X(120).
           05  REFT-CARGO-CLASS           PIC X(4).
           05  REFT-EXPIRY-DATE           PIC 9(8).
           05  REFT-EXPIRY-DATE-R REDEFINES REFT-EXPIRY-DATE.
               10  REFT-YYYY  PIC 9(4).
               10  REFT-MM    PIC 99.
               10  REFT-DD    PIC 99.
           05  REFT-BROKER-REF            PIC X(14).
           05  REFT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFT-PORT-OF-DISCHARGE     PIC X(5).
           05  REFT-COUNTRY-CODE          PIC X(2).
           05  REFT-APPROVED-FLAG         PIC X.
           05  REFT-FILLER          PIC X(35).
