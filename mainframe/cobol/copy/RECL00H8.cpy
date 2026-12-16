      * ==================================================================
      * COPYBOOK : RECL00H8 - LIABILITY RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECL00H8.
           05  RECL-REC-TYPE        PIC X(2).
           05  RECL-RECOVERY-NO           PIC X(12).
           05  RECL-LIABILITY-REF         PIC X(16).
           05  RECL-PORT-OF-LOADING       PIC X(5).
           05  RECL-EFFECTIVE-DATE        PIC 9(8).
           05  RECL-EFFECTIVE-DATE-R REDEFINES RECL-EFFECTIVE-DATE.
               10  RECL-YYYY  PIC 9(4).
               10  RECL-MM    PIC 99.
               10  RECL-DD    PIC 99.
           05  RECL-UPDATED-TS            PIC X(26).
           05  RECL-APPROVED-FLAG         PIC X.
           05  RECL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECL-CREATED-BY            PIC X(12).
           05  RECL-PRIORITY              PIC S9(9) COMP.
           05  RECL-FILLER          PIC X(36).
