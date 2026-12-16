      * ==================================================================
      * COPYBOOK : CARR07SW - GULF1REINSURANCE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARR07SW.
           05  CARR-REC-TYPE        PIC X(2).
           05  CARR-CARRIER-NO            PIC X(12).
           05  CARR-REINSURANCE-REF       PIC X(12).
           05  CARR-APPROVED-FLAG         PIC X.
           05  CARR-STATUS-CODE           PIC X(3).
           05  CARR-SETTLEMENT-DATE       PIC 9(8).
           05  CARR-SETTLEMENT-DATE-R REDEFINES CARR-SETTLEMENT-DATE.
               10  CARR-YYYY  PIC 9(4).
               10  CARR-MM    PIC 99.
               10  CARR-DD    PIC 99.
           05  CARR-PRIORITY              PIC S9(9) COMP.
           05  CARR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CARR-COUNTRY-CODE          PIC X(2).
           05  CARR-REMARKS               PIC X(120).
           05  CARR-EFFECTIVE-DATE        PIC 9(8).
           05  CARR-EFFECTIVE-DATE-R REDEFINES CARR-EFFECTIVE-DATE.
               10  CARR-YYYY  PIC 9(4).
               10  CARR-MM    PIC 99.
               10  CARR-DD    PIC 99.
           05  CARR-INSURED-NAME          PIC X(60).
           05  CARR-SURVEYOR-REF          PIC X(12).
           05  CARR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CARR-FILLER          PIC X(24).
