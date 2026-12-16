      * ==================================================================
      * COPYBOOK : INCF06K1 - AMER1FLEET INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCF06K1.
           05  INCF-REC-TYPE        PIC X(2).
           05  INCF-INCIDENT-NO           PIC X(12).
           05  INCF-FLEET-REF             PIC X(12).
           05  INCF-LINE-COUNT            PIC S9(9) COMP.
           05  INCF-EFFECTIVE-DATE        PIC 9(8).
           05  INCF-EFFECTIVE-DATE-R REDEFINES INCF-EFFECTIVE-DATE.
               10  INCF-YYYY  PIC 9(4).
               10  INCF-MM    PIC 99.
               10  INCF-DD    PIC 99.
           05  INCF-EXPIRY-DATE           PIC 9(8).
           05  INCF-EXPIRY-DATE-R REDEFINES INCF-EXPIRY-DATE.
               10  INCF-YYYY  PIC 9(4).
               10  INCF-MM    PIC 99.
               10  INCF-DD    PIC 99.
           05  INCF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INCF-CREATED-TS            PIC X(26).
           05  INCF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INCF-BROKER-REF            PIC X(14).
           05  INCF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCF-APPROVED-FLAG         PIC X.
           05  INCF-FILLER          PIC X(17).
