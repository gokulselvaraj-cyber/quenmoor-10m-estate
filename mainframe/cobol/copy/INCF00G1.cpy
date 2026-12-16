      * ==================================================================
      * COPYBOOK : INCF00G1 - FLEET INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCF00G1.
           05  INCF-REC-TYPE        PIC X(2).
           05  INCF-INCIDENT-NO           PIC X(12).
           05  INCF-FLEET-REF             PIC X(16).
           05  INCF-INSURED-NAME          PIC X(60).
           05  INCF-CREATED-BY            PIC X(12).
           05  INCF-EXPIRY-DATE           PIC 9(8).
           05  INCF-EXPIRY-DATE-R REDEFINES INCF-EXPIRY-DATE.
               10  INCF-YYYY  PIC 9(4).
               10  INCF-MM    PIC 99.
               10  INCF-DD    PIC 99.
           05  INCF-UPDATED-TS            PIC X(26).
           05  INCF-LINE-COUNT            PIC S9(9) COMP.
           05  INCF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCF-COUNTRY-CODE          PIC X(2).
           05  INCF-QUANTITY              PIC S9(9) COMP.
           05  INCF-FILLER          PIC X(17).
