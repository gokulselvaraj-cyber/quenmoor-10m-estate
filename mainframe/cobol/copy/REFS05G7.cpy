      * ==================================================================
      * COPYBOOK : REFS05G7 - EMEA1STORAGE REFERRAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  REFS05G7.
           05  REFS-REC-TYPE        PIC X(2).
           05  REFS-REFERRAL-NO           PIC X(12).
           05  REFS-STORAGE-REF           PIC X(10).
           05  REFS-SURVEYOR-REF          PIC X(12).
           05  REFS-PORT-OF-LOADING       PIC X(5).
           05  REFS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  REFS-PERIL-CODE            PIC X(4).
           05  REFS-CARGO-CLASS           PIC X(4).
           05  REFS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  REFS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  REFS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  REFS-EXPIRY-DATE           PIC 9(8).
           05  REFS-EXPIRY-DATE-R REDEFINES REFS-EXPIRY-DATE.
               10  REFS-YYYY  PIC 9(4).
               10  REFS-MM    PIC 99.
               10  REFS-DD    PIC 99.
           05  REFS-APPROVED-FLAG         PIC X.
           05  REFS-QUANTITY              PIC S9(9) COMP.
           05  REFS-FILLER          PIC X(23).
