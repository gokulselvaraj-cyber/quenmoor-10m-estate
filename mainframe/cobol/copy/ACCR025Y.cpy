      * ==================================================================
      * COPYBOOK : ACCR025Y - AMER REINSURANCE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCR025Y.
           05  ACCR-REC-TYPE        PIC X(2).
           05  ACCR-ACCUMULATION-NO       PIC X(12).
           05  ACCR-REINSURANCE-REF       PIC X(10).
           05  ACCR-LINE-COUNT            PIC S9(9) COMP.
           05  ACCR-CONTACT-EMAIL         PIC X(80).
           05  ACCR-APPROVED-FLAG         PIC X.
           05  ACCR-EFFECTIVE-DATE        PIC 9(8).
           05  ACCR-EFFECTIVE-DATE-R REDEFINES ACCR-EFFECTIVE-DATE.
               10  ACCR-YYYY  PIC 9(4).
               10  ACCR-MM    PIC 99.
               10  ACCR-DD    PIC 99.
           05  ACCR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ACCR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ACCR-COUNTRY-CODE          PIC X(2).
           05  ACCR-CREATED-BY            PIC X(12).
           05  ACCR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ACCR-REMARKS               PIC X(120).
           05  ACCR-FILLER          PIC X(38).
