      * ==================================================================
      * COPYBOOK : RETI0498 - BALTIC INLAND RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETI0498.
           05  RETI-REC-TYPE        PIC X(2).
           05  RETI-RETROCESSION-NO       PIC X(12).
           05  RETI-INLAND-REF            PIC X(10).
           05  RETI-QUANTITY              PIC S9(9) COMP.
           05  RETI-EFFECTIVE-DATE        PIC 9(8).
           05  RETI-EFFECTIVE-DATE-R REDEFINES RETI-EFFECTIVE-DATE.
               10  RETI-YYYY  PIC 9(4).
               10  RETI-MM    PIC 99.
               10  RETI-DD    PIC 99.
           05  RETI-INSURED-NAME          PIC X(60).
           05  RETI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RETI-EXPIRY-DATE           PIC 9(8).
           05  RETI-EXPIRY-DATE-R REDEFINES RETI-EXPIRY-DATE.
               10  RETI-YYYY  PIC 9(4).
               10  RETI-MM    PIC 99.
               10  RETI-DD    PIC 99.
           05  RETI-LIEN-FLAG             PIC X.
           05  RETI-SURVEYOR-REF          PIC X(12).
           05  RETI-FILLER          PIC X(36).
