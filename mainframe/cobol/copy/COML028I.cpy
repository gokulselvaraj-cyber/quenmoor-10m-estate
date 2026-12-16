      * ==================================================================
      * COPYBOOK : COML028I - NORDIC LIABILITY COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COML028I.
           05  COML-REC-TYPE        PIC X(2).
           05  COML-COMMISSION-NO         PIC X(12).
           05  COML-LIABILITY-REF         PIC X(12).
           05  COML-REMARKS               PIC X(120).
           05  COML-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COML-SETTLEMENT-DATE       PIC 9(8).
           05  COML-SETTLEMENT-DATE-R REDEFINES COML-SETTLEMENT-DATE.
               10  COML-YYYY  PIC 9(4).
               10  COML-MM    PIC 99.
               10  COML-DD    PIC 99.
           05  COML-PERIL-CODE            PIC X(4).
           05  COML-LINE-COUNT            PIC S9(9) COMP.
           05  COML-CREATED-BY            PIC X(12).
           05  COML-VESSEL-NAME           PIC X(40).
           05  COML-UPDATED-TS            PIC X(26).
           05  COML-FILLER          PIC X(34).
