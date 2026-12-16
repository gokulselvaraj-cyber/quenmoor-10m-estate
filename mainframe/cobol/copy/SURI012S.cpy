      * ==================================================================
      * COPYBOOK : SURI012S - EMEA INLAND SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURI012S.
           05  SURI-REC-TYPE        PIC X(2).
           05  SURI-SURVEYOR-NO           PIC X(12).
           05  SURI-INLAND-REF            PIC X(12).
           05  SURI-CREATED-TS            PIC X(26).
           05  SURI-PERIL-CODE            PIC X(4).
           05  SURI-REMARKS               PIC X(120).
           05  SURI-PORT-OF-DISCHARGE     PIC X(5).
           05  SURI-LIEN-FLAG             PIC X.
           05  SURI-SETTLEMENT-DATE       PIC 9(8).
           05  SURI-SETTLEMENT-DATE-R REDEFINES SURI-SETTLEMENT-DATE.
               10  SURI-YYYY  PIC 9(4).
               10  SURI-MM    PIC 99.
               10  SURI-DD    PIC 99.
           05  SURI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SURI-LINE-COUNT            PIC S9(9) COMP.
           05  SURI-FILLER          PIC X(20).
