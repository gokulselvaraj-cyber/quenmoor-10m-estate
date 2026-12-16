      * ==================================================================
      * COPYBOOK : BINL040S - BALTIC LIABILITY BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINL040S.
           05  BINL-REC-TYPE        PIC X(2).
           05  BINL-BINDER-NO             PIC X(12).
           05  BINL-LIABILITY-REF         PIC X(10).
           05  BINL-EFFECTIVE-DATE        PIC 9(8).
           05  BINL-EFFECTIVE-DATE-R REDEFINES BINL-EFFECTIVE-DATE.
               10  BINL-YYYY  PIC 9(4).
               10  BINL-MM    PIC 99.
               10  BINL-DD    PIC 99.
           05  BINL-PRIORITY              PIC S9(9) COMP.
           05  BINL-SETTLEMENT-DATE       PIC 9(8).
           05  BINL-SETTLEMENT-DATE-R REDEFINES BINL-SETTLEMENT-DATE.
               10  BINL-YYYY  PIC 9(4).
               10  BINL-MM    PIC 99.
               10  BINL-DD    PIC 99.
           05  BINL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINL-CREATED-TS            PIC X(26).
           05  BINL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINL-VOYAGE-REF            PIC X(16).
           05  BINL-LIEN-FLAG             PIC X.
           05  BINL-CONTACT-EMAIL         PIC X(80).
           05  BINL-COUNTRY-CODE          PIC X(2).
           05  BINL-VESSEL-NAME           PIC X(40).
           05  BINL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINL-FILLER          PIC X(20).
