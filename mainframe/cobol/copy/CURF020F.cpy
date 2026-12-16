      * ==================================================================
      * COPYBOOK : CURF020F - AMER FLEET CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURF020F.
           05  CURF-REC-TYPE        PIC X(2).
           05  CURF-CURRENCY-NO           PIC X(12).
           05  CURF-FLEET-REF             PIC X(10).
           05  CURF-EFFECTIVE-DATE        PIC 9(8).
           05  CURF-EFFECTIVE-DATE-R REDEFINES CURF-EFFECTIVE-DATE.
               10  CURF-YYYY  PIC 9(4).
               10  CURF-MM    PIC 99.
               10  CURF-DD    PIC 99.
           05  CURF-PORT-OF-DISCHARGE     PIC X(5).
           05  CURF-SETTLEMENT-DATE       PIC 9(8).
           05  CURF-SETTLEMENT-DATE-R REDEFINES CURF-SETTLEMENT-DATE.
               10  CURF-YYYY  PIC 9(4).
               10  CURF-MM    PIC 99.
               10  CURF-DD    PIC 99.
           05  CURF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURF-PERIL-CODE            PIC X(4).
           05  CURF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CURF-CURRENCY-CODE         PIC X(3).
           05  CURF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CURF-LIEN-FLAG             PIC X.
           05  CURF-SURVEYOR-REF          PIC X(12).
           05  CURF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CURF-UPDATED-TS            PIC X(26).
           05  CURF-FILLER          PIC X(31).
