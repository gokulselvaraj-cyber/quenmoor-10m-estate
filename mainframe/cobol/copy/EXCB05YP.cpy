      * ==================================================================
      * COPYBOOK : EXCB05YP - APAC1BROKER EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCB05YP.
           05  EXCB-REC-TYPE        PIC X(2).
           05  EXCB-EXCLUSION-NO          PIC X(12).
           05  EXCB-BROKER-REF            PIC X(10).
           05  EXCB-PORT-OF-LOADING       PIC X(5).
           05  EXCB-UPDATED-TS            PIC X(26).
           05  EXCB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCB-CARGO-CLASS           PIC X(4).
           05  EXCB-VOYAGE-REF            PIC X(16).
           05  EXCB-EFFECTIVE-DATE        PIC 9(8).
           05  EXCB-EFFECTIVE-DATE-R REDEFINES EXCB-EFFECTIVE-DATE.
               10  EXCB-YYYY  PIC 9(4).
               10  EXCB-MM    PIC 99.
               10  EXCB-DD    PIC 99.
           05  EXCB-PRIORITY              PIC S9(9) COMP.
           05  EXCB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  EXCB-QUANTITY              PIC S9(9) COMP.
           05  EXCB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCB-TREATY-REF            PIC X(12).
           05  EXCB-FILLER          PIC X(17).
