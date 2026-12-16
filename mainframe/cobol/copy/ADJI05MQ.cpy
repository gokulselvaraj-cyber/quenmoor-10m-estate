      * ==================================================================
      * COPYBOOK : ADJI05MQ - APAC1INLAND ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJI05MQ.
           05  ADJI-REC-TYPE        PIC X(2).
           05  ADJI-ADJUSTER-NO           PIC X(12).
           05  ADJI-INLAND-REF            PIC X(12).
           05  ADJI-SURVEYOR-REF          PIC X(12).
           05  ADJI-PORT-OF-LOADING       PIC X(5).
           05  ADJI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ADJI-PERIL-CODE            PIC X(4).
           05  ADJI-APPROVED-FLAG         PIC X.
           05  ADJI-CURRENCY-CODE         PIC X(3).
           05  ADJI-REMARKS               PIC X(120).
           05  ADJI-QUANTITY              PIC S9(9) COMP.
           05  ADJI-EFFECTIVE-DATE        PIC 9(8).
           05  ADJI-EFFECTIVE-DATE-R REDEFINES ADJI-EFFECTIVE-DATE.
               10  ADJI-YYYY  PIC 9(4).
               10  ADJI-MM    PIC 99.
               10  ADJI-DD    PIC 99.
           05  ADJI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ADJI-STATUS-CODE           PIC X(3).
           05  ADJI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ADJI-FILLER          PIC X(18).
