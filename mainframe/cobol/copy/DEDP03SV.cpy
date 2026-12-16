      * ==================================================================
      * COPYBOOK : DEDP03SV - GULF PROJECT DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDP03SV.
           05  DEDP-REC-TYPE        PIC X(2).
           05  DEDP-DEDUCTIBLE-NO         PIC X(12).
           05  DEDP-PROJECT-REF           PIC X(16).
           05  DEDP-LINE-COUNT            PIC S9(9) COMP.
           05  DEDP-PORT-OF-DISCHARGE     PIC X(5).
           05  DEDP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDP-PRIORITY              PIC S9(9) COMP.
           05  DEDP-EFFECTIVE-DATE        PIC 9(8).
           05  DEDP-EFFECTIVE-DATE-R REDEFINES DEDP-EFFECTIVE-DATE.
               10  DEDP-YYYY  PIC 9(4).
               10  DEDP-MM    PIC 99.
               10  DEDP-DD    PIC 99.
           05  DEDP-INSURED-NAME          PIC X(60).
           05  DEDP-UPDATED-TS            PIC X(26).
           05  DEDP-COUNTRY-CODE          PIC X(2).
           05  DEDP-LIEN-FLAG             PIC X.
           05  DEDP-VOYAGE-REF            PIC X(16).
           05  DEDP-CREATED-BY            PIC X(12).
           05  DEDP-EXPIRY-DATE           PIC 9(8).
           05  DEDP-EXPIRY-DATE-R REDEFINES DEDP-EXPIRY-DATE.
               10  DEDP-YYYY  PIC 9(4).
               10  DEDP-MM    PIC 99.
               10  DEDP-DD    PIC 99.
           05  DEDP-FILLER          PIC X(23).
