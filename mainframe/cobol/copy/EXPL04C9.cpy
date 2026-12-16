      * ==================================================================
      * COPYBOOK : EXPL04C9 - BALTIC LIABILITY EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPL04C9.
           05  EXPL-REC-TYPE        PIC X(2).
           05  EXPL-EXPOSURE-NO           PIC X(12).
           05  EXPL-LIABILITY-REF         PIC X(16).
           05  EXPL-EXPIRY-DATE           PIC 9(8).
           05  EXPL-EXPIRY-DATE-R REDEFINES EXPL-EXPIRY-DATE.
               10  EXPL-YYYY  PIC 9(4).
               10  EXPL-MM    PIC 99.
               10  EXPL-DD    PIC 99.
           05  EXPL-CREATED-BY            PIC X(12).
           05  EXPL-PRIORITY              PIC S9(9) COMP.
           05  EXPL-EFFECTIVE-DATE        PIC 9(8).
           05  EXPL-EFFECTIVE-DATE-R REDEFINES EXPL-EFFECTIVE-DATE.
               10  EXPL-YYYY  PIC 9(4).
               10  EXPL-MM    PIC 99.
               10  EXPL-DD    PIC 99.
           05  EXPL-CANCELLED-FLAG        PIC X.
           05  EXPL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXPL-CREATED-TS            PIC X(26).
           05  EXPL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXPL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXPL-LINE-COUNT            PIC S9(9) COMP.
           05  EXPL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXPL-FILLER          PIC X(25).
