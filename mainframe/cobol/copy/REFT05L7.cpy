      * ==================================================================
      * COPYBOOK : REFT05L7 - APAC1TRANSIT REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFT05L7.
           05  REFT-REC-TYPE        PIC X(2).
           05  REFT-REFERRAL-NO           PIC X(12).
           05  REFT-TRANSIT-REF           PIC X(16).
           05  REFT-REMARKS               PIC X(120).
           05  REFT-BROKER-REF            PIC X(14).
           05  REFT-PRIORITY              PIC S9(9) COMP.
           05  REFT-TREATY-REF            PIC X(12).
           05  REFT-PORT-OF-DISCHARGE     PIC X(5).
           05  REFT-QUANTITY              PIC S9(9) COMP.
           05  REFT-INSURED-NAME          PIC X(60).
           05  REFT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  REFT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFT-SURVEYOR-REF          PIC X(12).
           05  REFT-FILLER          PIC X(35).
