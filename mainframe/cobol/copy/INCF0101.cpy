      * ==================================================================
      * COPYBOOK : INCF0101 - EMEA FLEET INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCF0101.
           05  INCF-REC-TYPE        PIC X(2).
           05  INCF-INCIDENT-NO           PIC X(12).
           05  INCF-FLEET-REF             PIC X(10).
           05  INCF-PORT-OF-LOADING       PIC X(5).
           05  INCF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCF-QUANTITY              PIC S9(9) COMP.
           05  INCF-PORT-OF-DISCHARGE     PIC X(5).
           05  INCF-INSURED-NAME          PIC X(60).
           05  INCF-EFFECTIVE-DATE        PIC 9(8).
           05  INCF-EFFECTIVE-DATE-R REDEFINES INCF-EFFECTIVE-DATE.
               10  INCF-YYYY  PIC 9(4).
               10  INCF-MM    PIC 99.
               10  INCF-DD    PIC 99.
           05  INCF-CANCELLED-FLAG        PIC X.
           05  INCF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCF-FILLER          PIC X(17).
