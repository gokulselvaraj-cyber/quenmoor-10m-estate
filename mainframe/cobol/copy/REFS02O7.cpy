      * ==================================================================
      * COPYBOOK : REFS02O7 - NORDIC STORAGE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFS02O7.
           05  REFS-REC-TYPE        PIC X(2).
           05  REFS-REFERRAL-NO           PIC X(12).
           05  REFS-STORAGE-REF           PIC X(12).
           05  REFS-CREATED-TS            PIC X(26).
           05  REFS-VOYAGE-REF            PIC X(16).
           05  REFS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  REFS-TREATY-REF            PIC X(12).
           05  REFS-PERIL-CODE            PIC X(4).
           05  REFS-VESSEL-NAME           PIC X(40).
           05  REFS-CREATED-BY            PIC X(12).
           05  REFS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFS-STATUS-CODE           PIC X(3).
           05  REFS-CONTACT-EMAIL         PIC X(80).
           05  REFS-SETTLEMENT-DATE       PIC 9(8).
           05  REFS-SETTLEMENT-DATE-R REDEFINES REFS-SETTLEMENT-DATE.
               10  REFS-YYYY  PIC 9(4).
               10  REFS-MM    PIC 99.
               10  REFS-DD    PIC 99.
           05  REFS-FILLER          PIC X(23).
