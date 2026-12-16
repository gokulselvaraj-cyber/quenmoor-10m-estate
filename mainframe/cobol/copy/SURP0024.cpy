      * ==================================================================
      * COPYBOOK : SURP0024 - PROJECT SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURP0024.
           05  SURP-REC-TYPE        PIC X(2).
           05  SURP-SURVEYOR-NO           PIC X(12).
           05  SURP-PROJECT-REF           PIC X(10).
           05  SURP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SURP-EXPIRY-DATE           PIC 9(8).
           05  SURP-EXPIRY-DATE-R REDEFINES SURP-EXPIRY-DATE.
               10  SURP-YYYY  PIC 9(4).
               10  SURP-MM    PIC 99.
               10  SURP-DD    PIC 99.
           05  SURP-INSURED-NAME          PIC X(60).
           05  SURP-QUANTITY              PIC S9(9) COMP.
           05  SURP-CREATED-BY            PIC X(12).
           05  SURP-UPDATED-TS            PIC X(26).
           05  SURP-EFFECTIVE-DATE        PIC 9(8).
           05  SURP-EFFECTIVE-DATE-R REDEFINES SURP-EFFECTIVE-DATE.
               10  SURP-YYYY  PIC 9(4).
               10  SURP-MM    PIC 99.
               10  SURP-DD    PIC 99.
           05  SURP-LIEN-FLAG             PIC X.
           05  SURP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SURP-FILLER          PIC X(20).
