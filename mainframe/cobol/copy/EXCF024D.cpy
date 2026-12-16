      * ==================================================================
      * COPYBOOK : EXCF024D - AMER FLEET EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCF024D.
           05  EXCF-REC-TYPE        PIC X(2).
           05  EXCF-EXCLUSION-NO          PIC X(12).
           05  EXCF-FLEET-REF             PIC X(16).
           05  EXCF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCF-UPDATED-TS            PIC X(26).
           05  EXCF-CREATED-TS            PIC X(26).
           05  EXCF-PORT-OF-LOADING       PIC X(5).
           05  EXCF-EFFECTIVE-DATE        PIC 9(8).
           05  EXCF-EFFECTIVE-DATE-R REDEFINES EXCF-EFFECTIVE-DATE.
               10  EXCF-YYYY  PIC 9(4).
               10  EXCF-MM    PIC 99.
               10  EXCF-DD    PIC 99.
           05  EXCF-PRIORITY              PIC S9(9) COMP.
           05  EXCF-SETTLEMENT-DATE       PIC 9(8).
           05  EXCF-SETTLEMENT-DATE-R REDEFINES EXCF-SETTLEMENT-DATE.
               10  EXCF-YYYY  PIC 9(4).
               10  EXCF-MM    PIC 99.
               10  EXCF-DD    PIC 99.
           05  EXCF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCF-CANCELLED-FLAG        PIC X.
           05  EXCF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCF-BROKER-REF            PIC X(14).
           05  EXCF-FILLER          PIC X(29).
