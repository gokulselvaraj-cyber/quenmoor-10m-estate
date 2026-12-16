      * ==================================================================
      * COPYBOOK : EXCI06PF - NORDIC1INLAND EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCI06PF.
           05  EXCI-REC-TYPE        PIC X(2).
           05  EXCI-EXCESS-NO             PIC X(12).
           05  EXCI-INLAND-REF            PIC X(12).
           05  EXCI-LIEN-FLAG             PIC X.
           05  EXCI-SETTLEMENT-DATE       PIC 9(8).
           05  EXCI-SETTLEMENT-DATE-R REDEFINES EXCI-SETTLEMENT-DATE.
               10  EXCI-YYYY  PIC 9(4).
               10  EXCI-MM    PIC 99.
               10  EXCI-DD    PIC 99.
           05  EXCI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCI-INSURED-NAME          PIC X(60).
           05  EXCI-CANCELLED-FLAG        PIC X.
           05  EXCI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCI-SURVEYOR-REF          PIC X(12).
           05  EXCI-REMARKS               PIC X(120).
           05  EXCI-EFFECTIVE-DATE        PIC 9(8).
           05  EXCI-EFFECTIVE-DATE-R REDEFINES EXCI-EFFECTIVE-DATE.
               10  EXCI-YYYY  PIC 9(4).
               10  EXCI-MM    PIC 99.
               10  EXCI-DD    PIC 99.
           05  EXCI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCI-PERIL-CODE            PIC X(4).
           05  EXCI-FILLER          PIC X(19).
