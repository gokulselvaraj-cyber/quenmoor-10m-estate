      * ==================================================================
      * COPYBOOK : RECR01OK - AMER REINSURANCE RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECR01OK.
           05  RECR-REC-TYPE        PIC X(2).
           05  RECR-RECOVERY-NO           PIC X(12).
           05  RECR-REINSURANCE-REF       PIC X(10).
           05  RECR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECR-VOYAGE-REF            PIC X(16).
           05  RECR-SURVEYOR-REF          PIC X(12).
           05  RECR-PRIORITY              PIC S9(9) COMP.
           05  RECR-EFFECTIVE-DATE        PIC 9(8).
           05  RECR-EFFECTIVE-DATE-R REDEFINES RECR-EFFECTIVE-DATE.
               10  RECR-YYYY  PIC 9(4).
               10  RECR-MM    PIC 99.
               10  RECR-DD    PIC 99.
           05  RECR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECR-UPDATED-TS            PIC X(26).
           05  RECR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECR-FILLER          PIC X(36).
