      * ==================================================================
      * COPYBOOK : CESI01IV - APAC INLAND CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESI01IV.
           05  CESI-REC-TYPE        PIC X(2).
           05  CESI-CESSION-NO            PIC X(12).
           05  CESI-INLAND-REF            PIC X(10).
           05  CESI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESI-INSURED-NAME          PIC X(60).
           05  CESI-STATUS-CODE           PIC X(3).
           05  CESI-PORT-OF-DISCHARGE     PIC X(5).
           05  CESI-SETTLEMENT-DATE       PIC 9(8).
           05  CESI-SETTLEMENT-DATE-R REDEFINES CESI-SETTLEMENT-DATE.
               10  CESI-YYYY  PIC 9(4).
               10  CESI-MM    PIC 99.
               10  CESI-DD    PIC 99.
           05  CESI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CESI-PERIL-CODE            PIC X(4).
           05  CESI-LIEN-FLAG             PIC X.
           05  CESI-CANCELLED-FLAG        PIC X.
           05  CESI-FILLER          PIC X(23).
