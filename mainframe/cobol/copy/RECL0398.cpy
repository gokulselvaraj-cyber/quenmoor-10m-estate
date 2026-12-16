      * ==================================================================
      * COPYBOOK : RECL0398 - IBERIA LIABILITY RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECL0398.
           05  RECL-REC-TYPE        PIC X(2).
           05  RECL-RECOVERY-NO           PIC X(12).
           05  RECL-LIABILITY-REF         PIC X(12).
           05  RECL-EFFECTIVE-DATE        PIC 9(8).
           05  RECL-EFFECTIVE-DATE-R REDEFINES RECL-EFFECTIVE-DATE.
               10  RECL-YYYY  PIC 9(4).
               10  RECL-MM    PIC 99.
               10  RECL-DD    PIC 99.
           05  RECL-COUNTRY-CODE          PIC X(2).
           05  RECL-TREATY-REF            PIC X(12).
           05  RECL-CREATED-TS            PIC X(26).
           05  RECL-LINE-COUNT            PIC S9(9) COMP.
           05  RECL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECL-REMARKS               PIC X(120).
           05  RECL-CREATED-BY            PIC X(12).
           05  RECL-FILLER          PIC X(36).
