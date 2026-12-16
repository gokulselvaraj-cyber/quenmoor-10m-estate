      * ==================================================================
      * COPYBOOK : ALLT04CM - BALTIC TRANSIT ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLT04CM.
           05  ALLT-REC-TYPE        PIC X(2).
           05  ALLT-ALLOCATION-NO         PIC X(12).
           05  ALLT-TRANSIT-REF           PIC X(16).
           05  ALLT-EXPIRY-DATE           PIC 9(8).
           05  ALLT-EXPIRY-DATE-R REDEFINES ALLT-EXPIRY-DATE.
               10  ALLT-YYYY  PIC 9(4).
               10  ALLT-MM    PIC 99.
               10  ALLT-DD    PIC 99.
           05  ALLT-QUANTITY              PIC S9(9) COMP.
           05  ALLT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ALLT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLT-TREATY-REF            PIC X(12).
           05  ALLT-COUNTRY-CODE          PIC X(2).
           05  ALLT-UPDATED-TS            PIC X(26).
           05  ALLT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ALLT-INSURED-NAME          PIC X(60).
           05  ALLT-LIEN-FLAG             PIC X.
           05  ALLT-EFFECTIVE-DATE        PIC 9(8).
           05  ALLT-EFFECTIVE-DATE-R REDEFINES ALLT-EFFECTIVE-DATE.
               10  ALLT-YYYY  PIC 9(4).
               10  ALLT-MM    PIC 99.
               10  ALLT-DD    PIC 99.
           05  ALLT-CANCELLED-FLAG        PIC X.
           05  ALLT-FILLER          PIC X(38).
