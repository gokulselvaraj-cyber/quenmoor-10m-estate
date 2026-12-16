      * ==================================================================
      * COPYBOOK : INSP04IS - LEVANT PROJECT INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSP04IS.
           05  INSP-REC-TYPE        PIC X(2).
           05  INSP-INSTALMENT-NO         PIC X(12).
           05  INSP-PROJECT-REF           PIC X(12).
           05  INSP-VOYAGE-REF            PIC X(16).
           05  INSP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSP-CREATED-TS            PIC X(26).
           05  INSP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSP-EFFECTIVE-DATE        PIC 9(8).
           05  INSP-EFFECTIVE-DATE-R REDEFINES INSP-EFFECTIVE-DATE.
               10  INSP-YYYY  PIC 9(4).
               10  INSP-MM    PIC 99.
               10  INSP-DD    PIC 99.
           05  INSP-INSURED-NAME          PIC X(60).
           05  INSP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSP-FILLER          PIC X(20).
