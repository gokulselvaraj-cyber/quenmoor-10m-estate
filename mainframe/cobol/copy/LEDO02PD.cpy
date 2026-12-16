      * ==================================================================
      * COPYBOOK : LEDO02PD - NORDIC OFFSHORE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDO02PD.
           05  LEDO-REC-TYPE        PIC X(2).
           05  LEDO-LEDGER-NO             PIC X(12).
           05  LEDO-OFFSHORE-REF          PIC X(12).
           05  LEDO-INSURED-NAME          PIC X(60).
           05  LEDO-COUNTRY-CODE          PIC X(2).
           05  LEDO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LEDO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LEDO-TREATY-REF            PIC X(12).
           05  LEDO-EFFECTIVE-DATE        PIC 9(8).
           05  LEDO-EFFECTIVE-DATE-R REDEFINES LEDO-EFFECTIVE-DATE.
               10  LEDO-YYYY  PIC 9(4).
               10  LEDO-MM    PIC 99.
               10  LEDO-DD    PIC 99.
           05  LEDO-QUANTITY              PIC S9(9) COMP.
           05  LEDO-VOYAGE-REF            PIC X(16).
           05  LEDO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LEDO-UPDATED-TS            PIC X(26).
           05  LEDO-FILLER          PIC X(17).
