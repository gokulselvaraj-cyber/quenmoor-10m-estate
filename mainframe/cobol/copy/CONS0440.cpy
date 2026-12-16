      * ==================================================================
      * COPYBOOK : CONS0440 - BALTIC STORAGE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONS0440.
           05  CONS-REC-TYPE        PIC X(2).
           05  CONS-CONDITION-NO          PIC X(12).
           05  CONS-STORAGE-REF           PIC X(10).
           05  CONS-STATUS-CODE           PIC X(3).
           05  CONS-BROKER-REF            PIC X(14).
           05  CONS-SETTLEMENT-DATE       PIC 9(8).
           05  CONS-SETTLEMENT-DATE-R REDEFINES CONS-SETTLEMENT-DATE.
               10  CONS-YYYY  PIC 9(4).
               10  CONS-MM    PIC 99.
               10  CONS-DD    PIC 99.
           05  CONS-CONTACT-EMAIL         PIC X(80).
           05  CONS-EXPIRY-DATE           PIC 9(8).
           05  CONS-EXPIRY-DATE-R REDEFINES CONS-EXPIRY-DATE.
               10  CONS-YYYY  PIC 9(4).
               10  CONS-MM    PIC 99.
               10  CONS-DD    PIC 99.
           05  CONS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONS-SURVEYOR-REF          PIC X(12).
           05  CONS-FILLER          PIC X(16).
