      * ==================================================================
      * COPYBOOK : EXPI04R9 - LEVANT INLAND EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPI04R9.
           05  EXPI-REC-TYPE        PIC X(2).
           05  EXPI-EXPOSURE-NO           PIC X(12).
           05  EXPI-INLAND-REF            PIC X(12).
           05  EXPI-LINE-COUNT            PIC S9(9) COMP.
           05  EXPI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXPI-INSURED-NAME          PIC X(60).
           05  EXPI-COUNTRY-CODE          PIC X(2).
           05  EXPI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXPI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXPI-EXPIRY-DATE           PIC 9(8).
           05  EXPI-EXPIRY-DATE-R REDEFINES EXPI-EXPIRY-DATE.
               10  EXPI-YYYY  PIC 9(4).
               10  EXPI-MM    PIC 99.
               10  EXPI-DD    PIC 99.
           05  EXPI-CURRENCY-CODE         PIC X(3).
           05  EXPI-FILLER          PIC X(37).
