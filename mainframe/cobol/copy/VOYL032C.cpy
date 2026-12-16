      * ==================================================================
      * COPYBOOK : VOYL032C - IBERIA LIABILITY VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYL032C.
           05  VOYL-REC-TYPE        PIC X(2).
           05  VOYL-VOYAGE-NO             PIC X(12).
           05  VOYL-LIABILITY-REF         PIC X(16).
           05  VOYL-SETTLEMENT-DATE       PIC 9(8).
           05  VOYL-SETTLEMENT-DATE-R REDEFINES VOYL-SETTLEMENT-DATE.
               10  VOYL-YYYY  PIC 9(4).
               10  VOYL-MM    PIC 99.
               10  VOYL-DD    PIC 99.
           05  VOYL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VOYL-PRIORITY              PIC S9(9) COMP.
           05  VOYL-CANCELLED-FLAG        PIC X.
           05  VOYL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VOYL-EFFECTIVE-DATE        PIC 9(8).
           05  VOYL-EFFECTIVE-DATE-R REDEFINES VOYL-EFFECTIVE-DATE.
               10  VOYL-YYYY  PIC 9(4).
               10  VOYL-MM    PIC 99.
               10  VOYL-DD    PIC 99.
           05  VOYL-REMARKS               PIC X(120).
           05  VOYL-BROKER-REF            PIC X(14).
           05  VOYL-CREATED-TS            PIC X(26).
           05  VOYL-SURVEYOR-REF          PIC X(12).
           05  VOYL-FILLER          PIC X(28).
