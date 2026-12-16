      * ==================================================================
      * COPYBOOK : ALLL01IY - APAC LIABILITY ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLL01IY.
           05  ALLL-REC-TYPE        PIC X(2).
           05  ALLL-ALLOCATION-NO         PIC X(12).
           05  ALLL-LIABILITY-REF         PIC X(12).
           05  ALLL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ALLL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ALLL-PERIL-CODE            PIC X(4).
           05  ALLL-CREATED-TS            PIC X(26).
           05  ALLL-CONTACT-EMAIL         PIC X(80).
           05  ALLL-APPROVED-FLAG         PIC X.
           05  ALLL-INSURED-NAME          PIC X(60).
           05  ALLL-CURRENCY-CODE         PIC X(3).
           05  ALLL-SETTLEMENT-DATE       PIC 9(8).
           05  ALLL-SETTLEMENT-DATE-R REDEFINES ALLL-SETTLEMENT-DATE.
               10  ALLL-YYYY  PIC 9(4).
               10  ALLL-MM    PIC 99.
               10  ALLL-DD    PIC 99.
           05  ALLL-EXPIRY-DATE           PIC 9(8).
           05  ALLL-EXPIRY-DATE-R REDEFINES ALLL-EXPIRY-DATE.
               10  ALLL-YYYY  PIC 9(4).
               10  ALLL-MM    PIC 99.
               10  ALLL-DD    PIC 99.
           05  ALLL-COUNTRY-CODE          PIC X(2).
           05  ALLL-SURVEYOR-REF          PIC X(12).
           05  ALLL-FILLER          PIC X(26).
