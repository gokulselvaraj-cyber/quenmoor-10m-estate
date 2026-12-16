      * ==================================================================
      * COPYBOOK : LIMT059Q - EMEA1TRANSIT LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMT059Q.
           05  LIMT-REC-TYPE        PIC X(2).
           05  LIMT-LIMIT-NO              PIC X(12).
           05  LIMT-TRANSIT-REF           PIC X(16).
           05  LIMT-PRIORITY              PIC S9(9) COMP.
           05  LIMT-UPDATED-TS            PIC X(26).
           05  LIMT-SETTLEMENT-DATE       PIC 9(8).
           05  LIMT-SETTLEMENT-DATE-R REDEFINES LIMT-SETTLEMENT-DATE.
               10  LIMT-YYYY  PIC 9(4).
               10  LIMT-MM    PIC 99.
               10  LIMT-DD    PIC 99.
           05  LIMT-LIEN-FLAG             PIC X.
           05  LIMT-APPROVED-FLAG         PIC X.
           05  LIMT-BROKER-REF            PIC X(14).
           05  LIMT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LIMT-COUNTRY-CODE          PIC X(2).
           05  LIMT-CANCELLED-FLAG        PIC X.
           05  LIMT-FILLER          PIC X(30).
