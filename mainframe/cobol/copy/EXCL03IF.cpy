      * ==================================================================
      * COPYBOOK : EXCL03IF - GULF LIABILITY EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCL03IF.
           05  EXCL-REC-TYPE        PIC X(2).
           05  EXCL-EXCESS-NO             PIC X(12).
           05  EXCL-LIABILITY-REF         PIC X(10).
           05  EXCL-PRIORITY              PIC S9(9) COMP.
           05  EXCL-BROKER-REF            PIC X(14).
           05  EXCL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCL-APPROVED-FLAG         PIC X.
           05  EXCL-CONTACT-EMAIL         PIC X(80).
           05  EXCL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCL-CANCELLED-FLAG        PIC X.
           05  EXCL-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCL-QUANTITY              PIC S9(9) COMP.
           05  EXCL-PERIL-CODE            PIC X(4).
           05  EXCL-EFFECTIVE-DATE        PIC 9(8).
           05  EXCL-EFFECTIVE-DATE-R REDEFINES EXCL-EFFECTIVE-DATE.
               10  EXCL-YYYY  PIC 9(4).
               10  EXCL-MM    PIC 99.
               10  EXCL-DD    PIC 99.
           05  EXCL-FILLER          PIC X(31).
