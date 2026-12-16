      * ==================================================================
      * COPYBOOK : BINI027S - AMER INLAND BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINI027S.
           05  BINI-REC-TYPE        PIC X(2).
           05  BINI-BINDER-NO             PIC X(12).
           05  BINI-INLAND-REF            PIC X(10).
           05  BINI-BROKER-REF            PIC X(14).
           05  BINI-SURVEYOR-REF          PIC X(12).
           05  BINI-TREATY-REF            PIC X(12).
           05  BINI-EFFECTIVE-DATE        PIC 9(8).
           05  BINI-EFFECTIVE-DATE-R REDEFINES BINI-EFFECTIVE-DATE.
               10  BINI-YYYY  PIC 9(4).
               10  BINI-MM    PIC 99.
               10  BINI-DD    PIC 99.
           05  BINI-LINE-COUNT            PIC S9(9) COMP.
           05  BINI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BINI-QUANTITY              PIC S9(9) COMP.
           05  BINI-INSURED-NAME          PIC X(60).
           05  BINI-FILLER          PIC X(32).
