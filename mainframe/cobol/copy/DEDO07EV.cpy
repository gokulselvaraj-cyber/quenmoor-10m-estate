      * ==================================================================
      * COPYBOOK : DEDO07EV - IBERIA1OFFSHORE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDO07EV.
           05  DEDO-REC-TYPE        PIC X(2).
           05  DEDO-DEDUCTIBLE-NO         PIC X(12).
           05  DEDO-OFFSHORE-REF          PIC X(12).
           05  DEDO-REMARKS               PIC X(120).
           05  DEDO-VOYAGE-REF            PIC X(16).
           05  DEDO-APPROVED-FLAG         PIC X.
           05  DEDO-PRIORITY              PIC S9(9) COMP.
           05  DEDO-SURVEYOR-REF          PIC X(12).
           05  DEDO-EFFECTIVE-DATE        PIC 9(8).
           05  DEDO-EFFECTIVE-DATE-R REDEFINES DEDO-EFFECTIVE-DATE.
               10  DEDO-YYYY  PIC 9(4).
               10  DEDO-MM    PIC 99.
               10  DEDO-DD    PIC 99.
           05  DEDO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEDO-STATUS-CODE           PIC X(3).
           05  DEDO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDO-SETTLEMENT-DATE       PIC 9(8).
           05  DEDO-SETTLEMENT-DATE-R REDEFINES DEDO-SETTLEMENT-DATE.
               10  DEDO-YYYY  PIC 9(4).
               10  DEDO-MM    PIC 99.
               10  DEDO-DD    PIC 99.
           05  DEDO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEDO-CREATED-TS            PIC X(26).
           05  DEDO-FILLER          PIC X(23).
