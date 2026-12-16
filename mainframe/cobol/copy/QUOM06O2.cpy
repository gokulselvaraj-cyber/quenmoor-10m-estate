      * ==================================================================
      * COPYBOOK : QUOM06O2 - NORDIC1MARINE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOM06O2.
           05  QUOM-REC-TYPE        PIC X(2).
           05  QUOM-QUOTE-NO              PIC X(12).
           05  QUOM-MARINE-REF            PIC X(16).
           05  QUOM-LIEN-FLAG             PIC X.
           05  QUOM-CREATED-TS            PIC X(26).
           05  QUOM-UPDATED-TS            PIC X(26).
           05  QUOM-EFFECTIVE-DATE        PIC 9(8).
           05  QUOM-EFFECTIVE-DATE-R REDEFINES QUOM-EFFECTIVE-DATE.
               10  QUOM-YYYY  PIC 9(4).
               10  QUOM-MM    PIC 99.
               10  QUOM-DD    PIC 99.
           05  QUOM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  QUOM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOM-PERIL-CODE            PIC X(4).
           05  QUOM-BROKER-REF            PIC X(14).
           05  QUOM-INSURED-NAME          PIC X(60).
           05  QUOM-FILLER          PIC X(18).
