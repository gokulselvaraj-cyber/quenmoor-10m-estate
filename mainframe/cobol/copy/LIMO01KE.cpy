      * ==================================================================
      * COPYBOOK : LIMO01KE - APAC OFFSHORE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMO01KE.
           05  LIMO-REC-TYPE        PIC X(2).
           05  LIMO-LIMIT-NO              PIC X(12).
           05  LIMO-OFFSHORE-REF          PIC X(16).
           05  LIMO-SETTLEMENT-DATE       PIC 9(8).
           05  LIMO-SETTLEMENT-DATE-R REDEFINES LIMO-SETTLEMENT-DATE.
               10  LIMO-YYYY  PIC 9(4).
               10  LIMO-MM    PIC 99.
               10  LIMO-DD    PIC 99.
           05  LIMO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LIMO-INSURED-NAME          PIC X(60).
           05  LIMO-VOYAGE-REF            PIC X(16).
           05  LIMO-EFFECTIVE-DATE        PIC 9(8).
           05  LIMO-EFFECTIVE-DATE-R REDEFINES LIMO-EFFECTIVE-DATE.
               10  LIMO-YYYY  PIC 9(4).
               10  LIMO-MM    PIC 99.
               10  LIMO-DD    PIC 99.
           05  LIMO-PERIL-CODE            PIC X(4).
           05  LIMO-PORT-OF-LOADING       PIC X(5).
           05  LIMO-CREATED-BY            PIC X(12).
           05  LIMO-FILLER          PIC X(30).
