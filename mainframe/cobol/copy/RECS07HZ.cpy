      * ==================================================================
      * COPYBOOK : RECS07HZ - IBERIA1STORAGE RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECS07HZ.
           05  RECS-REC-TYPE        PIC X(2).
           05  RECS-RECONCILIATION-NO     PIC X(12).
           05  RECS-STORAGE-REF           PIC X(10).
           05  RECS-CONTACT-EMAIL         PIC X(80).
           05  RECS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECS-LIEN-FLAG             PIC X.
           05  RECS-BROKER-REF            PIC X(14).
           05  RECS-EFFECTIVE-DATE        PIC 9(8).
           05  RECS-EFFECTIVE-DATE-R REDEFINES RECS-EFFECTIVE-DATE.
               10  RECS-YYYY  PIC 9(4).
               10  RECS-MM    PIC 99.
               10  RECS-DD    PIC 99.
           05  RECS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECS-VESSEL-NAME           PIC X(40).
           05  RECS-EXPIRY-DATE           PIC 9(8).
           05  RECS-EXPIRY-DATE-R REDEFINES RECS-EXPIRY-DATE.
               10  RECS-YYYY  PIC 9(4).
               10  RECS-MM    PIC 99.
               10  RECS-DD    PIC 99.
           05  RECS-CARGO-CLASS           PIC X(4).
           05  RECS-COUNTRY-CODE          PIC X(2).
           05  RECS-FILLER          PIC X(39).
