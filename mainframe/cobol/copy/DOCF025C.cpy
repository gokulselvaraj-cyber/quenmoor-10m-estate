      * ==================================================================
      * COPYBOOK : DOCF025C - AMER FLEET DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCF025C.
           05  DOCF-REC-TYPE        PIC X(2).
           05  DOCF-DOCUMENT-NO           PIC X(12).
           05  DOCF-FLEET-REF             PIC X(10).
           05  DOCF-EFFECTIVE-DATE        PIC 9(8).
           05  DOCF-EFFECTIVE-DATE-R REDEFINES DOCF-EFFECTIVE-DATE.
               10  DOCF-YYYY  PIC 9(4).
               10  DOCF-MM    PIC 99.
               10  DOCF-DD    PIC 99.
           05  DOCF-SETTLEMENT-DATE       PIC 9(8).
           05  DOCF-SETTLEMENT-DATE-R REDEFINES DOCF-SETTLEMENT-DATE.
               10  DOCF-YYYY  PIC 9(4).
               10  DOCF-MM    PIC 99.
               10  DOCF-DD    PIC 99.
           05  DOCF-CREATED-BY            PIC X(12).
           05  DOCF-TREATY-REF            PIC X(12).
           05  DOCF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DOCF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DOCF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCF-FILLER          PIC X(16).
