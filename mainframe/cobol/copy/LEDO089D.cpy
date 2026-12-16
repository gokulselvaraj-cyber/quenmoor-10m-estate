      * ==================================================================
      * COPYBOOK : LEDO089D - GULF1OFFSHORE LEDGER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LEDO089D.
           05  LEDO-REC-TYPE        PIC X(2).
           05  LEDO-LEDGER-NO             PIC X(12).
           05  LEDO-OFFSHORE-REF          PIC X(16).
           05  LEDO-VESSEL-NAME           PIC X(40).
           05  LEDO-CURRENCY-CODE         PIC X(3).
           05  LEDO-EFFECTIVE-DATE        PIC 9(8).
           05  LEDO-EFFECTIVE-DATE-R REDEFINES LEDO-EFFECTIVE-DATE.
               10  LEDO-YYYY  PIC 9(4).
               10  LEDO-MM    PIC 99.
               10  LEDO-DD    PIC 99.
           05  LEDO-LIEN-FLAG             PIC X.
           05  LEDO-REMARKS               PIC X(120).
           05  LEDO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LEDO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LEDO-APPROVED-FLAG         PIC X.
           05  LEDO-PRIORITY              PIC S9(9) COMP.
           05  LEDO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LEDO-FILLER          PIC X(17).
