      * ==================================================================
      * COPYBOOK : ALLS05BM - EMEA1STORAGE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLS05BM.
           05  ALLS-REC-TYPE        PIC X(2).
           05  ALLS-ALLOCATION-NO         PIC X(12).
           05  ALLS-STORAGE-REF           PIC X(12).
           05  ALLS-COUNTRY-CODE          PIC X(2).
           05  ALLS-PERIL-CODE            PIC X(4).
           05  ALLS-LIEN-FLAG             PIC X.
           05  ALLS-SETTLEMENT-DATE       PIC 9(8).
           05  ALLS-SETTLEMENT-DATE-R REDEFINES ALLS-SETTLEMENT-DATE.
               10  ALLS-YYYY  PIC 9(4).
               10  ALLS-MM    PIC 99.
               10  ALLS-DD    PIC 99.
           05  ALLS-LINE-COUNT            PIC S9(9) COMP.
           05  ALLS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLS-PORT-OF-DISCHARGE     PIC X(5).
           05  ALLS-SURVEYOR-REF          PIC X(12).
           05  ALLS-FILLER          PIC X(26).
