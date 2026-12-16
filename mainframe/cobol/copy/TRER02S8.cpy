      * ==================================================================
      * COPYBOOK : TRER02S8 - IBERIA REINSURANCE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TRER02S8.
           05  TRER-REC-TYPE        PIC X(2).
           05  TRER-TREATY-NO             PIC X(12).
           05  TRER-REINSURANCE-REF       PIC X(12).
           05  TRER-CURRENCY-CODE         PIC X(3).
           05  TRER-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TRER-EFFECTIVE-DATE        PIC 9(8).
           05  TRER-EFFECTIVE-DATE-R REDEFINES TRER-EFFECTIVE-DATE.
               10  TRER-YYYY  PIC 9(4).
               10  TRER-MM    PIC 99.
               10  TRER-DD    PIC 99.
           05  TRER-LIEN-FLAG             PIC X.
           05  TRER-TREATY-REF            PIC X(12).
           05  TRER-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TRER-CREATED-TS            PIC X(26).
           05  TRER-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TRER-UPDATED-TS            PIC X(26).
           05  TRER-PRIORITY              PIC S9(9) COMP.
           05  TRER-BROKER-REF            PIC X(14).
           05  TRER-PERIL-CODE            PIC X(4).
           05  TRER-FILLER          PIC X(24).
