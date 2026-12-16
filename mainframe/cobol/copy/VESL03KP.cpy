      * ==================================================================
      * COPYBOOK : VESL03KP - GULF LIABILITY VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESL03KP.
           05  VESL-REC-TYPE        PIC X(2).
           05  VESL-VESSEL-NO             PIC X(12).
           05  VESL-LIABILITY-REF         PIC X(12).
           05  VESL-VOYAGE-REF            PIC X(16).
           05  VESL-SETTLEMENT-DATE       PIC 9(8).
           05  VESL-SETTLEMENT-DATE-R REDEFINES VESL-SETTLEMENT-DATE.
               10  VESL-YYYY  PIC 9(4).
               10  VESL-MM    PIC 99.
               10  VESL-DD    PIC 99.
           05  VESL-TREATY-REF            PIC X(12).
           05  VESL-PERIL-CODE            PIC X(4).
           05  VESL-PORT-OF-LOADING       PIC X(5).
           05  VESL-CREATED-BY            PIC X(12).
           05  VESL-CARGO-CLASS           PIC X(4).
           05  VESL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VESL-EFFECTIVE-DATE        PIC 9(8).
           05  VESL-EFFECTIVE-DATE-R REDEFINES VESL-EFFECTIVE-DATE.
               10  VESL-YYYY  PIC 9(4).
               10  VESL-MM    PIC 99.
               10  VESL-DD    PIC 99.
           05  VESL-FILLER          PIC X(17).
