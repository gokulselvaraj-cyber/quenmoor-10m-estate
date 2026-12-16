      * ==================================================================
      * COPYBOOK : BORS01ZX - AMER STORAGE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORS01ZX.
           05  BORS-REC-TYPE        PIC X(2).
           05  BORS-BORDEREAU-NO          PIC X(12).
           05  BORS-STORAGE-REF           PIC X(16).
           05  BORS-SETTLEMENT-DATE       PIC 9(8).
           05  BORS-SETTLEMENT-DATE-R REDEFINES BORS-SETTLEMENT-DATE.
               10  BORS-YYYY  PIC 9(4).
               10  BORS-MM    PIC 99.
               10  BORS-DD    PIC 99.
           05  BORS-SURVEYOR-REF          PIC X(12).
           05  BORS-EFFECTIVE-DATE        PIC 9(8).
           05  BORS-EFFECTIVE-DATE-R REDEFINES BORS-EFFECTIVE-DATE.
               10  BORS-YYYY  PIC 9(4).
               10  BORS-MM    PIC 99.
               10  BORS-DD    PIC 99.
           05  BORS-APPROVED-FLAG         PIC X.
           05  BORS-TREATY-REF            PIC X(12).
           05  BORS-INSURED-NAME          PIC X(60).
           05  BORS-QUANTITY              PIC S9(9) COMP.
           05  BORS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BORS-FILLER          PIC X(37).
