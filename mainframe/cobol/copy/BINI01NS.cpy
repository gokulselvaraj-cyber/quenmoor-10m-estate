      * ==================================================================
      * COPYBOOK : BINI01NS - APAC INLAND BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINI01NS.
           05  BINI-REC-TYPE        PIC X(2).
           05  BINI-BINDER-NO             PIC X(12).
           05  BINI-INLAND-REF            PIC X(12).
           05  BINI-EFFECTIVE-DATE        PIC 9(8).
           05  BINI-EFFECTIVE-DATE-R REDEFINES BINI-EFFECTIVE-DATE.
               10  BINI-YYYY  PIC 9(4).
               10  BINI-MM    PIC 99.
               10  BINI-DD    PIC 99.
           05  BINI-LIEN-FLAG             PIC X.
           05  BINI-CURRENCY-CODE         PIC X(3).
           05  BINI-QUANTITY              PIC S9(9) COMP.
           05  BINI-TREATY-REF            PIC X(12).
           05  BINI-CREATED-BY            PIC X(12).
           05  BINI-CONTACT-EMAIL         PIC X(80).
           05  BINI-CANCELLED-FLAG        PIC X.
           05  BINI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BINI-CREATED-TS            PIC X(26).
           05  BINI-FILLER          PIC X(32).
