      * ==================================================================
      * COPYBOOK : BINB01XS - AMER BROKER BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINB01XS.
           05  BINB-REC-TYPE        PIC X(2).
           05  BINB-BINDER-NO             PIC X(12).
           05  BINB-BROKER-REF            PIC X(10).
           05  BINB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINB-CANCELLED-FLAG        PIC X.
           05  BINB-INSURED-NAME          PIC X(60).
           05  BINB-APPROVED-FLAG         PIC X.
           05  BINB-LIEN-FLAG             PIC X.
           05  BINB-CREATED-BY            PIC X(12).
           05  BINB-TREATY-REF            PIC X(12).
           05  BINB-STATUS-CODE           PIC X(3).
           05  BINB-SETTLEMENT-DATE       PIC 9(8).
           05  BINB-SETTLEMENT-DATE-R REDEFINES BINB-SETTLEMENT-DATE.
               10  BINB-YYYY  PIC 9(4).
               10  BINB-MM    PIC 99.
               10  BINB-DD    PIC 99.
           05  BINB-CONTACT-EMAIL         PIC X(80).
           05  BINB-FILLER          PIC X(32).
