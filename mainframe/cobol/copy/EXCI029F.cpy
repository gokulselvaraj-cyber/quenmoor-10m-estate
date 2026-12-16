      * ==================================================================
      * COPYBOOK : EXCI029F - NORDIC INLAND EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCI029F.
           05  EXCI-REC-TYPE        PIC X(2).
           05  EXCI-EXCESS-NO             PIC X(12).
           05  EXCI-INLAND-REF            PIC X(12).
           05  EXCI-CREATED-TS            PIC X(26).
           05  EXCI-UPDATED-TS            PIC X(26).
           05  EXCI-QUANTITY              PIC S9(9) COMP.
           05  EXCI-CANCELLED-FLAG        PIC X.
           05  EXCI-REMARKS               PIC X(120).
           05  EXCI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCI-TREATY-REF            PIC X(12).
           05  EXCI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCI-BROKER-REF            PIC X(14).
           05  EXCI-SETTLEMENT-DATE       PIC 9(8).
           05  EXCI-SETTLEMENT-DATE-R REDEFINES EXCI-SETTLEMENT-DATE.
               10  EXCI-YYYY  PIC 9(4).
               10  EXCI-MM    PIC 99.
               10  EXCI-DD    PIC 99.
           05  EXCI-EFFECTIVE-DATE        PIC 9(8).
           05  EXCI-EFFECTIVE-DATE-R REDEFINES EXCI-EFFECTIVE-DATE.
               10  EXCI-YYYY  PIC 9(4).
               10  EXCI-MM    PIC 99.
               10  EXCI-DD    PIC 99.
           05  EXCI-FILLER          PIC X(19).
