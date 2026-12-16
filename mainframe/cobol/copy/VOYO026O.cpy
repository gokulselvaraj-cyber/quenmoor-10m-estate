      * ==================================================================
      * COPYBOOK : VOYO026O - AMER OFFSHORE VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYO026O.
           05  VOYO-REC-TYPE        PIC X(2).
           05  VOYO-VOYAGE-NO             PIC X(12).
           05  VOYO-OFFSHORE-REF          PIC X(16).
           05  VOYO-SURVEYOR-REF          PIC X(12).
           05  VOYO-INSURED-NAME          PIC X(60).
           05  VOYO-EFFECTIVE-DATE        PIC 9(8).
           05  VOYO-EFFECTIVE-DATE-R REDEFINES VOYO-EFFECTIVE-DATE.
               10  VOYO-YYYY  PIC 9(4).
               10  VOYO-MM    PIC 99.
               10  VOYO-DD    PIC 99.
           05  VOYO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYO-UPDATED-TS            PIC X(26).
           05  VOYO-CURRENCY-CODE         PIC X(3).
           05  VOYO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VOYO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VOYO-VOYAGE-REF            PIC X(16).
           05  VOYO-REMARKS               PIC X(120).
           05  VOYO-PERIL-CODE            PIC X(4).
           05  VOYO-FILLER          PIC X(16).
