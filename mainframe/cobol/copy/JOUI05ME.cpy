      * ==================================================================
      * COPYBOOK : JOUI05ME - APAC1INLAND JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUI05ME.
           05  JOUI-REC-TYPE        PIC X(2).
           05  JOUI-JOURNAL-NO            PIC X(12).
           05  JOUI-INLAND-REF            PIC X(16).
           05  JOUI-SURVEYOR-REF          PIC X(12).
           05  JOUI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  JOUI-INSURED-NAME          PIC X(60).
           05  JOUI-EFFECTIVE-DATE        PIC 9(8).
           05  JOUI-EFFECTIVE-DATE-R REDEFINES JOUI-EFFECTIVE-DATE.
               10  JOUI-YYYY  PIC 9(4).
               10  JOUI-MM    PIC 99.
               10  JOUI-DD    PIC 99.
           05  JOUI-CREATED-BY            PIC X(12).
           05  JOUI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  JOUI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  JOUI-UPDATED-TS            PIC X(26).
           05  JOUI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUI-REMARKS               PIC X(120).
           05  JOUI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  JOUI-LINE-COUNT            PIC S9(9) COMP.
           05  JOUI-FILLER          PIC X(30).
