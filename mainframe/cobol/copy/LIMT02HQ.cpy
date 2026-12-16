      * ==================================================================
      * COPYBOOK : LIMT02HQ - NORDIC TRANSIT LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMT02HQ.
           05  LIMT-REC-TYPE        PIC X(2).
           05  LIMT-LIMIT-NO              PIC X(12).
           05  LIMT-TRANSIT-REF           PIC X(10).
           05  LIMT-CREATED-TS            PIC X(26).
           05  LIMT-COUNTRY-CODE          PIC X(2).
           05  LIMT-SETTLEMENT-DATE       PIC 9(8).
           05  LIMT-SETTLEMENT-DATE-R REDEFINES LIMT-SETTLEMENT-DATE.
               10  LIMT-YYYY  PIC 9(4).
               10  LIMT-MM    PIC 99.
               10  LIMT-DD    PIC 99.
           05  LIMT-STATUS-CODE           PIC X(3).
           05  LIMT-PERIL-CODE            PIC X(4).
           05  LIMT-LIEN-FLAG             PIC X.
           05  LIMT-PORT-OF-LOADING       PIC X(5).
           05  LIMT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LIMT-CARGO-CLASS           PIC X(4).
           05  LIMT-VOYAGE-REF            PIC X(16).
           05  LIMT-FILLER          PIC X(30).
