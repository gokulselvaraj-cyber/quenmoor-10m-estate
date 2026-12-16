      * ==================================================================
      * COPYBOOK : STAB02TL - IBERIA BROKER STATEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  STAB02TL.
           05  STAB-REC-TYPE        PIC X(2).
           05  STAB-STATEMENT-NO          PIC X(12).
           05  STAB-BROKER-REF            PIC X(10).
           05  STAB-STATUS-CODE           PIC X(3).
           05  STAB-LINE-COUNT            PIC S9(9) COMP.
           05  STAB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  STAB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  STAB-SETTLEMENT-DATE       PIC 9(8).
           05  STAB-SETTLEMENT-DATE-R REDEFINES STAB-SETTLEMENT-DATE.
               10  STAB-YYYY  PIC 9(4).
               10  STAB-MM    PIC 99.
               10  STAB-DD    PIC 99.
           05  STAB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  STAB-SURVEYOR-REF          PIC X(12).
           05  STAB-COUNTRY-CODE          PIC X(2).
           05  STAB-CANCELLED-FLAG        PIC X.
           05  STAB-FILLER          PIC X(25).
