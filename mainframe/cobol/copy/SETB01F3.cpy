      * ==================================================================
      * COPYBOOK : SETB01F3 - APAC BROKER SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETB01F3.
           05  SETB-REC-TYPE        PIC X(2).
           05  SETB-SETTLEMENT-NO         PIC X(12).
           05  SETB-BROKER-REF            PIC X(10).
           05  SETB-EXPIRY-DATE           PIC 9(8).
           05  SETB-EXPIRY-DATE-R REDEFINES SETB-EXPIRY-DATE.
               10  SETB-YYYY  PIC 9(4).
               10  SETB-MM    PIC 99.
               10  SETB-DD    PIC 99.
           05  SETB-EFFECTIVE-DATE        PIC 9(8).
           05  SETB-EFFECTIVE-DATE-R REDEFINES SETB-EFFECTIVE-DATE.
               10  SETB-YYYY  PIC 9(4).
               10  SETB-MM    PIC 99.
               10  SETB-DD    PIC 99.
           05  SETB-REMARKS               PIC X(120).
           05  SETB-STATUS-CODE           PIC X(3).
           05  SETB-APPROVED-FLAG         PIC X.
           05  SETB-CURRENCY-CODE         PIC X(3).
           05  SETB-COUNTRY-CODE          PIC X(2).
           05  SETB-PRIORITY              PIC S9(9) COMP.
           05  SETB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SETB-CANCELLED-FLAG        PIC X.
           05  SETB-FILLER          PIC X(31).
