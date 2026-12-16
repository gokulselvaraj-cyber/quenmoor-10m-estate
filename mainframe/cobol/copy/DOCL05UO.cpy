      * ==================================================================
      * COPYBOOK : DOCL05UO - APAC1LIABILITY DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCL05UO.
           05  DOCL-REC-TYPE        PIC X(2).
           05  DOCL-DOCUMENT-NO           PIC X(12).
           05  DOCL-LIABILITY-REF         PIC X(12).
           05  DOCL-CURRENCY-CODE         PIC X(3).
           05  DOCL-COUNTRY-CODE          PIC X(2).
           05  DOCL-TREATY-REF            PIC X(12).
           05  DOCL-INSURED-NAME          PIC X(60).
           05  DOCL-CANCELLED-FLAG        PIC X.
           05  DOCL-APPROVED-FLAG         PIC X.
           05  DOCL-SETTLEMENT-DATE       PIC 9(8).
           05  DOCL-SETTLEMENT-DATE-R REDEFINES DOCL-SETTLEMENT-DATE.
               10  DOCL-YYYY  PIC 9(4).
               10  DOCL-MM    PIC 99.
               10  DOCL-DD    PIC 99.
           05  DOCL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DOCL-LINE-COUNT            PIC S9(9) COMP.
           05  DOCL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DOCL-FILLER          PIC X(16).
