      * ==================================================================
      * COPYBOOK : INSM062R - APAC1MARINE INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSM062R.
           05  INSM-REC-TYPE        PIC X(2).
           05  INSM-INSURED-NO            PIC X(12).
           05  INSM-MARINE-REF            PIC X(16).
           05  INSM-EFFECTIVE-DATE        PIC 9(8).
           05  INSM-EFFECTIVE-DATE-R REDEFINES INSM-EFFECTIVE-DATE.
               10  INSM-YYYY  PIC 9(4).
               10  INSM-MM    PIC 99.
               10  INSM-DD    PIC 99.
           05  INSM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSM-PERIL-CODE            PIC X(4).
           05  INSM-LIEN-FLAG             PIC X.
           05  INSM-QUANTITY              PIC S9(9) COMP.
           05  INSM-VOYAGE-REF            PIC X(16).
           05  INSM-CREATED-TS            PIC X(26).
           05  INSM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSM-FILLER          PIC X(19).
