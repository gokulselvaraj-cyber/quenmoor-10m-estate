      * ==================================================================
      * COPYBOOK : REFS0107 - EMEA STORAGE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFS0107.
           05  REFS-REC-TYPE        PIC X(2).
           05  REFS-REFERRAL-NO           PIC X(12).
           05  REFS-STORAGE-REF           PIC X(10).
           05  REFS-PORT-OF-LOADING       PIC X(5).
           05  REFS-PORT-OF-DISCHARGE     PIC X(5).
           05  REFS-COUNTRY-CODE          PIC X(2).
           05  REFS-CONTACT-EMAIL         PIC X(80).
           05  REFS-TREATY-REF            PIC X(12).
           05  REFS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  REFS-VOYAGE-REF            PIC X(16).
           05  REFS-SETTLEMENT-DATE       PIC 9(8).
           05  REFS-SETTLEMENT-DATE-R REDEFINES REFS-SETTLEMENT-DATE.
               10  REFS-YYYY  PIC 9(4).
               10  REFS-MM    PIC 99.
               10  REFS-DD    PIC 99.
           05  REFS-PRIORITY              PIC S9(9) COMP.
           05  REFS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REFS-INSURED-NAME          PIC X(60).
           05  REFS-CARGO-CLASS           PIC X(4).
           05  REFS-FILLER          PIC X(23).
