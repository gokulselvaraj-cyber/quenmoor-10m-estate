      * ==================================================================
      * COPYBOOK : COMB019I - APAC BROKER COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMB019I.
           05  COMB-REC-TYPE        PIC X(2).
           05  COMB-COMMISSION-NO         PIC X(12).
           05  COMB-BROKER-REF            PIC X(12).
           05  COMB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMB-UPDATED-TS            PIC X(26).
           05  COMB-COUNTRY-CODE          PIC X(2).
           05  COMB-PORT-OF-DISCHARGE     PIC X(5).
           05  COMB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COMB-CONTACT-EMAIL         PIC X(80).
           05  COMB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMB-EXPIRY-DATE           PIC 9(8).
           05  COMB-EXPIRY-DATE-R REDEFINES COMB-EXPIRY-DATE.
               10  COMB-YYYY  PIC 9(4).
               10  COMB-MM    PIC 99.
               10  COMB-DD    PIC 99.
           05  COMB-APPROVED-FLAG         PIC X.
           05  COMB-EFFECTIVE-DATE        PIC 9(8).
           05  COMB-EFFECTIVE-DATE-R REDEFINES COMB-EFFECTIVE-DATE.
               10  COMB-YYYY  PIC 9(4).
               10  COMB-MM    PIC 99.
               10  COMB-DD    PIC 99.
           05  COMB-FILLER          PIC X(22).
