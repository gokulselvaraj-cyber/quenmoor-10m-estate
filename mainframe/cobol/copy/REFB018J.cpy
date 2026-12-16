      * ==================================================================
      * COPYBOOK : REFB018J - APAC BROKER REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFB018J.
           05  REFB-REC-TYPE        PIC X(2).
           05  REFB-REFERRAL-NO           PIC X(12).
           05  REFB-BROKER-REF            PIC X(10).
           05  REFB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REFB-UPDATED-TS            PIC X(26).
           05  REFB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  REFB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFB-LIEN-FLAG             PIC X.
           05  REFB-SURVEYOR-REF          PIC X(12).
           05  REFB-PORT-OF-DISCHARGE     PIC X(5).
           05  REFB-FILLER          PIC X(35).
