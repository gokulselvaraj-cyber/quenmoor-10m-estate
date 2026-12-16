      * ==================================================================
      * COPYBOOK : JOUP005Q - PROJECT JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUP005Q.
           05  JOUP-REC-TYPE        PIC X(2).
           05  JOUP-JOURNAL-NO            PIC X(12).
           05  JOUP-PROJECT-REF           PIC X(12).
           05  JOUP-CREATED-BY            PIC X(12).
           05  JOUP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUP-REMARKS               PIC X(120).
           05  JOUP-EXPIRY-DATE           PIC 9(8).
           05  JOUP-EXPIRY-DATE-R REDEFINES JOUP-EXPIRY-DATE.
               10  JOUP-YYYY  PIC 9(4).
               10  JOUP-MM    PIC 99.
               10  JOUP-DD    PIC 99.
           05  JOUP-CARGO-CLASS           PIC X(4).
           05  JOUP-PORT-OF-LOADING       PIC X(5).
           05  JOUP-CONTACT-EMAIL         PIC X(80).
           05  JOUP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUP-COUNTRY-CODE          PIC X(2).
           05  JOUP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  JOUP-CANCELLED-FLAG        PIC X.
           05  JOUP-BROKER-REF            PIC X(14).
           05  JOUP-FILLER          PIC X(30).
