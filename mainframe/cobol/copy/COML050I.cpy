      * ==================================================================
      * COPYBOOK : COML050I - EMEA1LIABILITY COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COML050I.
           05  COML-REC-TYPE        PIC X(2).
           05  COML-COMMISSION-NO         PIC X(12).
           05  COML-LIABILITY-REF         PIC X(12).
           05  COML-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COML-UPDATED-TS            PIC X(26).
           05  COML-SETTLEMENT-DATE       PIC 9(8).
           05  COML-SETTLEMENT-DATE-R REDEFINES COML-SETTLEMENT-DATE.
               10  COML-YYYY  PIC 9(4).
               10  COML-MM    PIC 99.
               10  COML-DD    PIC 99.
           05  COML-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COML-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COML-SURVEYOR-REF          PIC X(12).
           05  COML-CURRENCY-CODE         PIC X(3).
           05  COML-EXPIRY-DATE           PIC 9(8).
           05  COML-EXPIRY-DATE-R REDEFINES COML-EXPIRY-DATE.
               10  COML-YYYY  PIC 9(4).
               10  COML-MM    PIC 99.
               10  COML-DD    PIC 99.
           05  COML-CREATED-BY            PIC X(12).
           05  COML-CANCELLED-FLAG        PIC X.
           05  COML-FILLER          PIC X(34).
