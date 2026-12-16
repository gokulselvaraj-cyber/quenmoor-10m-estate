      * ==================================================================
      * COPYBOOK : ENDI03ST - GULF INLAND ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDI03ST.
           05  ENDI-REC-TYPE        PIC X(2).
           05  ENDI-ENDORSEMENT-NO        PIC X(12).
           05  ENDI-INLAND-REF            PIC X(10).
           05  ENDI-EFFECTIVE-DATE        PIC 9(8).
           05  ENDI-EFFECTIVE-DATE-R REDEFINES ENDI-EFFECTIVE-DATE.
               10  ENDI-YYYY  PIC 9(4).
               10  ENDI-MM    PIC 99.
               10  ENDI-DD    PIC 99.
           05  ENDI-REMARKS               PIC X(120).
           05  ENDI-PORT-OF-LOADING       PIC X(5).
           05  ENDI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDI-LINE-COUNT            PIC S9(9) COMP.
           05  ENDI-SETTLEMENT-DATE       PIC 9(8).
           05  ENDI-SETTLEMENT-DATE-R REDEFINES ENDI-SETTLEMENT-DATE.
               10  ENDI-YYYY  PIC 9(4).
               10  ENDI-MM    PIC 99.
               10  ENDI-DD    PIC 99.
           05  ENDI-APPROVED-FLAG         PIC X.
           05  ENDI-FILLER          PIC X(21).
