      * ==================================================================
      * COPYBOOK : REFS06K7 - AMER1STORAGE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFS06K7.
           05  REFS-REC-TYPE        PIC X(2).
           05  REFS-REFERRAL-NO           PIC X(12).
           05  REFS-STORAGE-REF           PIC X(10).
           05  REFS-PORT-OF-LOADING       PIC X(5).
           05  REFS-VESSEL-NAME           PIC X(40).
           05  REFS-SETTLEMENT-DATE       PIC 9(8).
           05  REFS-SETTLEMENT-DATE-R REDEFINES REFS-SETTLEMENT-DATE.
               10  REFS-YYYY  PIC 9(4).
               10  REFS-MM    PIC 99.
               10  REFS-DD    PIC 99.
           05  REFS-TREATY-REF            PIC X(12).
           05  REFS-CANCELLED-FLAG        PIC X.
           05  REFS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REFS-COUNTRY-CODE          PIC X(2).
           05  REFS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  REFS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  REFS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  REFS-UPDATED-TS            PIC X(26).
           05  REFS-FILLER          PIC X(23).
