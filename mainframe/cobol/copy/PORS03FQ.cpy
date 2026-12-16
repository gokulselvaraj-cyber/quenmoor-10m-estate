      * ==================================================================
      * COPYBOOK : PORS03FQ - GULF STORAGE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORS03FQ.
           05  PORS-REC-TYPE        PIC X(2).
           05  PORS-PORT-NO               PIC X(12).
           05  PORS-STORAGE-REF           PIC X(16).
           05  PORS-CREATED-TS            PIC X(26).
           05  PORS-QUANTITY              PIC S9(9) COMP.
           05  PORS-PORT-OF-DISCHARGE     PIC X(5).
           05  PORS-CONTACT-EMAIL         PIC X(80).
           05  PORS-CREATED-BY            PIC X(12).
           05  PORS-EFFECTIVE-DATE        PIC 9(8).
           05  PORS-EFFECTIVE-DATE-R REDEFINES PORS-EFFECTIVE-DATE.
               10  PORS-YYYY  PIC 9(4).
               10  PORS-MM    PIC 99.
               10  PORS-DD    PIC 99.
           05  PORS-CURRENCY-CODE         PIC X(3).
           05  PORS-EXPIRY-DATE           PIC 9(8).
           05  PORS-EXPIRY-DATE-R REDEFINES PORS-EXPIRY-DATE.
               10  PORS-YYYY  PIC 9(4).
               10  PORS-MM    PIC 99.
               10  PORS-DD    PIC 99.
           05  PORS-CANCELLED-FLAG        PIC X.
           05  PORS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PORS-VESSEL-NAME           PIC X(40).
           05  PORS-FILLER          PIC X(30).
