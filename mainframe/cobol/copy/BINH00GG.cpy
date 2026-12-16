      * ==================================================================
      * COPYBOOK : BINH00GG - HULL BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINH00GG.
           05  BINH-REC-TYPE        PIC X(2).
           05  BINH-BINDER-NO             PIC X(12).
           05  BINH-HULL-REF              PIC X(16).
           05  BINH-EFFECTIVE-DATE        PIC 9(8).
           05  BINH-EFFECTIVE-DATE-R REDEFINES BINH-EFFECTIVE-DATE.
               10  BINH-YYYY  PIC 9(4).
               10  BINH-MM    PIC 99.
               10  BINH-DD    PIC 99.
           05  BINH-CURRENCY-CODE         PIC X(3).
           05  BINH-INSURED-NAME          PIC X(60).
           05  BINH-QUANTITY              PIC S9(9) COMP.
           05  BINH-SURVEYOR-REF          PIC X(12).
           05  BINH-SETTLEMENT-DATE       PIC 9(8).
           05  BINH-SETTLEMENT-DATE-R REDEFINES BINH-SETTLEMENT-DATE.
               10  BINH-YYYY  PIC 9(4).
               10  BINH-MM    PIC 99.
               10  BINH-DD    PIC 99.
           05  BINH-BROKER-REF            PIC X(14).
           05  BINH-CREATED-BY            PIC X(12).
           05  BINH-FILLER          PIC X(32).
