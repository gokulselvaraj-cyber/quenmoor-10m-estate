      * ==================================================================
      * COPYBOOK : EXPL02O9 - NORDIC LIABILITY EXPOSURE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXPL02O9.
           05  EXPL-REC-TYPE        PIC X(2).
           05  EXPL-EXPOSURE-NO           PIC X(12).
           05  EXPL-LIABILITY-REF         PIC X(12).
           05  EXPL-STATUS-CODE           PIC X(3).
           05  EXPL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXPL-QUANTITY              PIC S9(9) COMP.
           05  EXPL-CONTACT-EMAIL         PIC X(80).
           05  EXPL-INSURED-NAME          PIC X(60).
           05  EXPL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXPL-EFFECTIVE-DATE        PIC 9(8).
           05  EXPL-EFFECTIVE-DATE-R REDEFINES EXPL-EFFECTIVE-DATE.
               10  EXPL-YYYY  PIC 9(4).
               10  EXPL-MM    PIC 99.
               10  EXPL-DD    PIC 99.
           05  EXPL-FILLER          PIC X(25).
