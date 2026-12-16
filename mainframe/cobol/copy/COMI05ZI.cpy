      * ==================================================================
      * COPYBOOK : COMI05ZI - APAC1INLAND COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMI05ZI.
           05  COMI-REC-TYPE        PIC X(2).
           05  COMI-COMMISSION-NO         PIC X(12).
           05  COMI-INLAND-REF            PIC X(12).
           05  COMI-UPDATED-TS            PIC X(26).
           05  COMI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  COMI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  COMI-EFFECTIVE-DATE        PIC 9(8).
           05  COMI-EFFECTIVE-DATE-R REDEFINES COMI-EFFECTIVE-DATE.
               10  COMI-YYYY  PIC 9(4).
               10  COMI-MM    PIC 99.
               10  COMI-DD    PIC 99.
           05  COMI-INSURED-NAME          PIC X(60).
           05  COMI-SURVEYOR-REF          PIC X(12).
           05  COMI-LINE-COUNT            PIC S9(9) COMP.
           05  COMI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COMI-BROKER-REF            PIC X(14).
           05  COMI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMI-FILLER          PIC X(22).
