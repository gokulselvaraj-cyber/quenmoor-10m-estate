      * ==================================================================
      * COPYBOOK : EXCS02ED - NORDIC STORAGE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCS02ED.
           05  EXCS-REC-TYPE        PIC X(2).
           05  EXCS-EXCLUSION-NO          PIC X(12).
           05  EXCS-STORAGE-REF           PIC X(10).
           05  EXCS-CARGO-CLASS           PIC X(4).
           05  EXCS-EFFECTIVE-DATE        PIC 9(8).
           05  EXCS-EFFECTIVE-DATE-R REDEFINES EXCS-EFFECTIVE-DATE.
               10  EXCS-YYYY  PIC 9(4).
               10  EXCS-MM    PIC 99.
               10  EXCS-DD    PIC 99.
           05  EXCS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCS-TREATY-REF            PIC X(12).
           05  EXCS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCS-SURVEYOR-REF          PIC X(12).
           05  EXCS-QUANTITY              PIC S9(9) COMP.
           05  EXCS-APPROVED-FLAG         PIC X.
           05  EXCS-FILLER          PIC X(29).
