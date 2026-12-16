      * ==================================================================
      * COPYBOOK : MANL01FZ - APAC LIABILITY MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANL01FZ.
           05  MANL-REC-TYPE        PIC X(2).
           05  MANL-MANIFEST-NO           PIC X(12).
           05  MANL-LIABILITY-REF         PIC X(10).
           05  MANL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  MANL-CREATED-BY            PIC X(12).
           05  MANL-QUANTITY              PIC S9(9) COMP.
           05  MANL-BROKER-REF            PIC X(14).
           05  MANL-REMARKS               PIC X(120).
           05  MANL-CANCELLED-FLAG        PIC X.
           05  MANL-CARGO-CLASS           PIC X(4).
           05  MANL-CONTACT-EMAIL         PIC X(80).
           05  MANL-FILLER          PIC X(39).
