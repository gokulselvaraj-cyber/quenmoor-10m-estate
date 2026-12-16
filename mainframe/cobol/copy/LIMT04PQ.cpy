      * ==================================================================
      * COPYBOOK : LIMT04PQ - LEVANT TRANSIT LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMT04PQ.
           05  LIMT-REC-TYPE        PIC X(2).
           05  LIMT-LIMIT-NO              PIC X(12).
           05  LIMT-TRANSIT-REF           PIC X(12).
           05  LIMT-CURRENCY-CODE         PIC X(3).
           05  LIMT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LIMT-CARGO-CLASS           PIC X(4).
           05  LIMT-LINE-COUNT            PIC S9(9) COMP.
           05  LIMT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LIMT-STATUS-CODE           PIC X(3).
           05  LIMT-PORT-OF-LOADING       PIC X(5).
           05  LIMT-EFFECTIVE-DATE        PIC 9(8).
           05  LIMT-EFFECTIVE-DATE-R REDEFINES LIMT-EFFECTIVE-DATE.
               10  LIMT-YYYY  PIC 9(4).
               10  LIMT-MM    PIC 99.
               10  LIMT-DD    PIC 99.
           05  LIMT-EXPIRY-DATE           PIC 9(8).
           05  LIMT-EXPIRY-DATE-R REDEFINES LIMT-EXPIRY-DATE.
               10  LIMT-YYYY  PIC 9(4).
               10  LIMT-MM    PIC 99.
               10  LIMT-DD    PIC 99.
           05  LIMT-BROKER-REF            PIC X(14).
           05  LIMT-FILLER          PIC X(30).
