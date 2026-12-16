      * ==================================================================
      * COPYBOOK : HOLM07XZ - GULF1MARINE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLM07XZ.
           05  HOLM-REC-TYPE        PIC X(2).
           05  HOLM-HOLD-NO               PIC X(12).
           05  HOLM-MARINE-REF            PIC X(10).
           05  HOLM-TREATY-REF            PIC X(12).
           05  HOLM-APPROVED-FLAG         PIC X.
           05  HOLM-CANCELLED-FLAG        PIC X.
           05  HOLM-STATUS-CODE           PIC X(3).
           05  HOLM-CONTACT-EMAIL         PIC X(80).
           05  HOLM-PRIORITY              PIC S9(9) COMP.
           05  HOLM-EFFECTIVE-DATE        PIC 9(8).
           05  HOLM-EFFECTIVE-DATE-R REDEFINES HOLM-EFFECTIVE-DATE.
               10  HOLM-YYYY  PIC 9(4).
               10  HOLM-MM    PIC 99.
               10  HOLM-DD    PIC 99.
           05  HOLM-INSURED-NAME          PIC X(60).
           05  HOLM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  HOLM-SETTLEMENT-DATE       PIC 9(8).
           05  HOLM-SETTLEMENT-DATE-R REDEFINES HOLM-SETTLEMENT-DATE.
               10  HOLM-YYYY  PIC 9(4).
               10  HOLM-MM    PIC 99.
               10  HOLM-DD    PIC 99.
           05  HOLM-PERIL-CODE            PIC X(4).
           05  HOLM-COUNTRY-CODE          PIC X(2).
           05  HOLM-FILLER          PIC X(39).
