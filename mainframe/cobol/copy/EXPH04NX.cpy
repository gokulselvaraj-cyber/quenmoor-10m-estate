      * ==================================================================
      * COPYBOOK : EXPH04NX - LEVANT HULL EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPH04NX.
           05  EXPH-REC-TYPE        PIC X(2).
           05  EXPH-EXPOSURE-NO           PIC X(12).
           05  EXPH-HULL-REF              PIC X(10).
           05  EXPH-PERIL-CODE            PIC X(4).
           05  EXPH-PORT-OF-LOADING       PIC X(5).
           05  EXPH-SETTLEMENT-DATE       PIC 9(8).
           05  EXPH-SETTLEMENT-DATE-R REDEFINES EXPH-SETTLEMENT-DATE.
               10  EXPH-YYYY  PIC 9(4).
               10  EXPH-MM    PIC 99.
               10  EXPH-DD    PIC 99.
           05  EXPH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXPH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXPH-COUNTRY-CODE          PIC X(2).
           05  EXPH-UPDATED-TS            PIC X(26).
           05  EXPH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPH-SURVEYOR-REF          PIC X(12).
           05  EXPH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXPH-LINE-COUNT            PIC S9(9) COMP.
           05  EXPH-FILLER          PIC X(37).
