      * ==================================================================
      * COPYBOOK : LIMT06XQ - NORDIC1TRANSIT LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMT06XQ.
           05  LIMT-REC-TYPE        PIC X(2).
           05  LIMT-LIMIT-NO              PIC X(12).
           05  LIMT-TRANSIT-REF           PIC X(10).
           05  LIMT-BROKER-REF            PIC X(14).
           05  LIMT-LINE-COUNT            PIC S9(9) COMP.
           05  LIMT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LIMT-VOYAGE-REF            PIC X(16).
           05  LIMT-CONTACT-EMAIL         PIC X(80).
           05  LIMT-CREATED-TS            PIC X(26).
           05  LIMT-INSURED-NAME          PIC X(60).
           05  LIMT-EXPIRY-DATE           PIC 9(8).
           05  LIMT-EXPIRY-DATE-R REDEFINES LIMT-EXPIRY-DATE.
               10  LIMT-YYYY  PIC 9(4).
               10  LIMT-MM    PIC 99.
               10  LIMT-DD    PIC 99.
           05  LIMT-FILLER          PIC X(30).
