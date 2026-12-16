      * ==================================================================
      * COPYBOOK : JOUR01EQ - APAC REINSURANCE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUR01EQ.
           05  JOUR-REC-TYPE        PIC X(2).
           05  JOUR-JOURNAL-NO            PIC X(12).
           05  JOUR-REINSURANCE-REF       PIC X(10).
           05  JOUR-VESSEL-NAME           PIC X(40).
           05  JOUR-BROKER-REF            PIC X(14).
           05  JOUR-CONTACT-EMAIL         PIC X(80).
           05  JOUR-CURRENCY-CODE         PIC X(3).
           05  JOUR-STATUS-CODE           PIC X(3).
           05  JOUR-EXPIRY-DATE           PIC 9(8).
           05  JOUR-EXPIRY-DATE-R REDEFINES JOUR-EXPIRY-DATE.
               10  JOUR-YYYY  PIC 9(4).
               10  JOUR-MM    PIC 99.
               10  JOUR-DD    PIC 99.
           05  JOUR-LIEN-FLAG             PIC X.
           05  JOUR-EFFECTIVE-DATE        PIC 9(8).
           05  JOUR-EFFECTIVE-DATE-R REDEFINES JOUR-EFFECTIVE-DATE.
               10  JOUR-YYYY  PIC 9(4).
               10  JOUR-MM    PIC 99.
               10  JOUR-DD    PIC 99.
           05  JOUR-CREATED-TS            PIC X(26).
           05  JOUR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUR-FILLER          PIC X(18).
