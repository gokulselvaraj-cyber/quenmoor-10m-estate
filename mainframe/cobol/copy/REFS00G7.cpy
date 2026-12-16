      * ==================================================================
      * COPYBOOK : REFS00G7 - STORAGE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFS00G7.
           05  REFS-REC-TYPE        PIC X(2).
           05  REFS-REFERRAL-NO           PIC X(12).
           05  REFS-STORAGE-REF           PIC X(16).
           05  REFS-SURVEYOR-REF          PIC X(12).
           05  REFS-INSURED-NAME          PIC X(60).
           05  REFS-CREATED-BY            PIC X(12).
           05  REFS-CANCELLED-FLAG        PIC X.
           05  REFS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REFS-PORT-OF-DISCHARGE     PIC X(5).
           05  REFS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFS-CONTACT-EMAIL         PIC X(80).
           05  REFS-FILLER          PIC X(23).
