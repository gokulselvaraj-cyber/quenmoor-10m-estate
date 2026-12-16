      * ==================================================================
      * COPYBOOK : QUOO0232 - AMER OFFSHORE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOO0232.
           05  QUOO-REC-TYPE        PIC X(2).
           05  QUOO-QUOTE-NO              PIC X(12).
           05  QUOO-OFFSHORE-REF          PIC X(16).
           05  QUOO-TREATY-REF            PIC X(12).
           05  QUOO-LINE-COUNT            PIC S9(9) COMP.
           05  QUOO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  QUOO-STATUS-CODE           PIC X(3).
           05  QUOO-INSURED-NAME          PIC X(60).
           05  QUOO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  QUOO-PERIL-CODE            PIC X(4).
           05  QUOO-EFFECTIVE-DATE        PIC 9(8).
           05  QUOO-EFFECTIVE-DATE-R REDEFINES QUOO-EFFECTIVE-DATE.
               10  QUOO-YYYY  PIC 9(4).
               10  QUOO-MM    PIC 99.
               10  QUOO-DD    PIC 99.
           05  QUOO-REMARKS               PIC X(120).
           05  QUOO-SETTLEMENT-DATE       PIC 9(8).
           05  QUOO-SETTLEMENT-DATE-R REDEFINES QUOO-SETTLEMENT-DATE.
               10  QUOO-YYYY  PIC 9(4).
               10  QUOO-MM    PIC 99.
               10  QUOO-DD    PIC 99.
           05  QUOO-CREATED-BY            PIC X(12).
           05  QUOO-FILLER          PIC X(30).
