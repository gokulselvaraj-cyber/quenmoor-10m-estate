      * ==================================================================
      * COPYBOOK : INST05R3 - APAC1TRANSIT INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INST05R3.
           05  INST-REC-TYPE        PIC X(2).
           05  INST-INSURED-NO            PIC X(12).
           05  INST-TRANSIT-REF           PIC X(10).
           05  INST-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INST-CANCELLED-FLAG        PIC X.
           05  INST-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INST-REMARKS               PIC X(120).
           05  INST-QUANTITY              PIC S9(9) COMP.
           05  INST-PRIORITY              PIC S9(9) COMP.
           05  INST-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INST-EFFECTIVE-DATE        PIC 9(8).
           05  INST-EFFECTIVE-DATE-R REDEFINES INST-EFFECTIVE-DATE.
               10  INST-YYYY  PIC 9(4).
               10  INST-MM    PIC 99.
               10  INST-DD    PIC 99.
           05  INST-FILLER          PIC X(31).
