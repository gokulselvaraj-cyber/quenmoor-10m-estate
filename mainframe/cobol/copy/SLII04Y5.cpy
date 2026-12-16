      * ==================================================================
      * COPYBOOK : SLII04Y5 - LEVANT INLAND SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLII04Y5.
           05  SLII-REC-TYPE        PIC X(2).
           05  SLII-SLIP-NO               PIC X(12).
           05  SLII-INLAND-REF            PIC X(10).
           05  SLII-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SLII-CREATED-BY            PIC X(12).
           05  SLII-INSURED-NAME          PIC X(60).
           05  SLII-TREATY-REF            PIC X(12).
           05  SLII-SETTLEMENT-DATE       PIC 9(8).
           05  SLII-SETTLEMENT-DATE-R REDEFINES SLII-SETTLEMENT-DATE.
               10  SLII-YYYY  PIC 9(4).
               10  SLII-MM    PIC 99.
               10  SLII-DD    PIC 99.
           05  SLII-SURVEYOR-REF          PIC X(12).
           05  SLII-CARGO-CLASS           PIC X(4).
           05  SLII-EFFECTIVE-DATE        PIC 9(8).
           05  SLII-EFFECTIVE-DATE-R REDEFINES SLII-EFFECTIVE-DATE.
               10  SLII-YYYY  PIC 9(4).
               10  SLII-MM    PIC 99.
               10  SLII-DD    PIC 99.
           05  SLII-PERIL-CODE            PIC X(4).
           05  SLII-CURRENCY-CODE         PIC X(3).
           05  SLII-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SLII-APPROVED-FLAG         PIC X.
           05  SLII-FILLER          PIC X(21).
