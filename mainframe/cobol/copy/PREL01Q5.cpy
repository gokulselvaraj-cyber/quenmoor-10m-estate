      * ==================================================================
      * COPYBOOK : PREL01Q5 - AMER LIABILITY PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREL01Q5.
           05  PREL-REC-TYPE        PIC X(2).
           05  PREL-PREMIUM-NO            PIC X(12).
           05  PREL-LIABILITY-REF         PIC X(12).
           05  PREL-CURRENCY-CODE         PIC X(3).
           05  PREL-CREATED-TS            PIC X(26).
           05  PREL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PREL-UPDATED-TS            PIC X(26).
           05  PREL-VOYAGE-REF            PIC X(16).
           05  PREL-VESSEL-NAME           PIC X(40).
           05  PREL-CONTACT-EMAIL         PIC X(80).
           05  PREL-SURVEYOR-REF          PIC X(12).
           05  PREL-CANCELLED-FLAG        PIC X.
           05  PREL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PREL-BROKER-REF            PIC X(14).
           05  PREL-FILLER          PIC X(21).
