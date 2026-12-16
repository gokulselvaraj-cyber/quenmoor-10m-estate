      * ==================================================================
      * COPYBOOK : LIMT045Q - BALTIC TRANSIT LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMT045Q.
           05  LIMT-REC-TYPE        PIC X(2).
           05  LIMT-LIMIT-NO              PIC X(12).
           05  LIMT-TRANSIT-REF           PIC X(16).
           05  LIMT-STATUS-CODE           PIC X(3).
           05  LIMT-COUNTRY-CODE          PIC X(2).
           05  LIMT-UPDATED-TS            PIC X(26).
           05  LIMT-CREATED-BY            PIC X(12).
           05  LIMT-CARGO-CLASS           PIC X(4).
           05  LIMT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMT-CURRENCY-CODE         PIC X(3).
           05  LIMT-CONTACT-EMAIL         PIC X(80).
           05  LIMT-FILLER          PIC X(30).
