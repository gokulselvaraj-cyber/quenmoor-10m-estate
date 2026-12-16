      * ==================================================================
      * COPYBOOK : REFS0747 - NORDIC1STORAGE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFS0747.
           05  REFS-REC-TYPE        PIC X(2).
           05  REFS-REFERRAL-NO           PIC X(12).
           05  REFS-STORAGE-REF           PIC X(12).
           05  REFS-EXPIRY-DATE           PIC 9(8).
           05  REFS-EXPIRY-DATE-R REDEFINES REFS-EXPIRY-DATE.
               10  REFS-YYYY  PIC 9(4).
               10  REFS-MM    PIC 99.
               10  REFS-DD    PIC 99.
           05  REFS-LIEN-FLAG             PIC X.
           05  REFS-PORT-OF-DISCHARGE     PIC X(5).
           05  REFS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REFS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  REFS-UPDATED-TS            PIC X(26).
           05  REFS-CANCELLED-FLAG        PIC X.
           05  REFS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  REFS-PERIL-CODE            PIC X(4).
           05  REFS-FILLER          PIC X(23).
