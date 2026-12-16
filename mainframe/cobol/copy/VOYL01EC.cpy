      * ==================================================================
      * COPYBOOK : VOYL01EC - APAC LIABILITY VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYL01EC.
           05  VOYL-REC-TYPE        PIC X(2).
           05  VOYL-VOYAGE-NO             PIC X(12).
           05  VOYL-LIABILITY-REF         PIC X(10).
           05  VOYL-EFFECTIVE-DATE        PIC 9(8).
           05  VOYL-EFFECTIVE-DATE-R REDEFINES VOYL-EFFECTIVE-DATE.
               10  VOYL-YYYY  PIC 9(4).
               10  VOYL-MM    PIC 99.
               10  VOYL-DD    PIC 99.
           05  VOYL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VOYL-TREATY-REF            PIC X(12).
           05  VOYL-UPDATED-TS            PIC X(26).
           05  VOYL-PRIORITY              PIC S9(9) COMP.
           05  VOYL-SURVEYOR-REF          PIC X(12).
           05  VOYL-QUANTITY              PIC S9(9) COMP.
           05  VOYL-INSURED-NAME          PIC X(60).
           05  VOYL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VOYL-FILLER          PIC X(28).
