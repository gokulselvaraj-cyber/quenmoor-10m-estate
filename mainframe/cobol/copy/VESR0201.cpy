      * ==================================================================
      * COPYBOOK : VESR0201 - AMER REINSURANCE VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESR0201.
           05  VESR-REC-TYPE        PIC X(2).
           05  VESR-VESSEL-NO             PIC X(12).
           05  VESR-REINSURANCE-REF       PIC X(12).
           05  VESR-SURVEYOR-REF          PIC X(12).
           05  VESR-EFFECTIVE-DATE        PIC 9(8).
           05  VESR-EFFECTIVE-DATE-R REDEFINES VESR-EFFECTIVE-DATE.
               10  VESR-YYYY  PIC 9(4).
               10  VESR-MM    PIC 99.
               10  VESR-DD    PIC 99.
           05  VESR-CURRENCY-CODE         PIC X(3).
           05  VESR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  VESR-TREATY-REF            PIC X(12).
           05  VESR-STATUS-CODE           PIC X(3).
           05  VESR-QUANTITY              PIC S9(9) COMP.
           05  VESR-CANCELLED-FLAG        PIC X.
           05  VESR-CARGO-CLASS           PIC X(4).
           05  VESR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VESR-CREATED-BY            PIC X(12).
           05  VESR-FILLER          PIC X(17).
