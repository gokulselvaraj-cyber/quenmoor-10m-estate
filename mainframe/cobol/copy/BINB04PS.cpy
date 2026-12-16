      * ==================================================================
      * COPYBOOK : BINB04PS - LEVANT BROKER BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINB04PS.
           05  BINB-REC-TYPE        PIC X(2).
           05  BINB-BINDER-NO             PIC X(12).
           05  BINB-BROKER-REF            PIC X(10).
           05  BINB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BINB-LINE-COUNT            PIC S9(9) COMP.
           05  BINB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BINB-STATUS-CODE           PIC X(3).
           05  BINB-CANCELLED-FLAG        PIC X.
           05  BINB-PRIORITY              PIC S9(9) COMP.
           05  BINB-EFFECTIVE-DATE        PIC 9(8).
           05  BINB-EFFECTIVE-DATE-R REDEFINES BINB-EFFECTIVE-DATE.
               10  BINB-YYYY  PIC 9(4).
               10  BINB-MM    PIC 99.
               10  BINB-DD    PIC 99.
           05  BINB-TREATY-REF            PIC X(12).
           05  BINB-VOYAGE-REF            PIC X(16).
           05  BINB-UPDATED-TS            PIC X(26).
           05  BINB-CREATED-TS            PIC X(26).
           05  BINB-FILLER          PIC X(32).
