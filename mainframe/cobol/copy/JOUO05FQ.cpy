      * ==================================================================
      * COPYBOOK : JOUO05FQ - EMEA1OFFSHORE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUO05FQ.
           05  JOUO-REC-TYPE        PIC X(2).
           05  JOUO-JOURNAL-NO            PIC X(12).
           05  JOUO-OFFSHORE-REF          PIC X(10).
           05  JOUO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  JOUO-INSURED-NAME          PIC X(60).
           05  JOUO-SETTLEMENT-DATE       PIC 9(8).
           05  JOUO-SETTLEMENT-DATE-R REDEFINES JOUO-SETTLEMENT-DATE.
               10  JOUO-YYYY  PIC 9(4).
               10  JOUO-MM    PIC 99.
               10  JOUO-DD    PIC 99.
           05  JOUO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  JOUO-QUANTITY              PIC S9(9) COMP.
           05  JOUO-EXPIRY-DATE           PIC 9(8).
           05  JOUO-EXPIRY-DATE-R REDEFINES JOUO-EXPIRY-DATE.
               10  JOUO-YYYY  PIC 9(4).
               10  JOUO-MM    PIC 99.
               10  JOUO-DD    PIC 99.
           05  JOUO-STATUS-CODE           PIC X(3).
           05  JOUO-EFFECTIVE-DATE        PIC 9(8).
           05  JOUO-EFFECTIVE-DATE-R REDEFINES JOUO-EFFECTIVE-DATE.
               10  JOUO-YYYY  PIC 9(4).
               10  JOUO-MM    PIC 99.
               10  JOUO-DD    PIC 99.
           05  JOUO-FILLER          PIC X(30).
