      * ==================================================================
      * COPYBOOK : QUOO00F2 - OFFSHORE QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOO00F2.
           05  QUOO-REC-TYPE        PIC X(2).
           05  QUOO-QUOTE-NO              PIC X(12).
           05  QUOO-OFFSHORE-REF          PIC X(12).
           05  QUOO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  QUOO-VESSEL-NAME           PIC X(40).
           05  QUOO-INSURED-NAME          PIC X(60).
           05  QUOO-APPROVED-FLAG         PIC X.
           05  QUOO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  QUOO-QUANTITY              PIC S9(9) COMP.
           05  QUOO-CREATED-TS            PIC X(26).
           05  QUOO-EFFECTIVE-DATE        PIC 9(8).
           05  QUOO-EFFECTIVE-DATE-R REDEFINES QUOO-EFFECTIVE-DATE.
               10  QUOO-YYYY  PIC 9(4).
               10  QUOO-MM    PIC 99.
               10  QUOO-DD    PIC 99.
           05  QUOO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOO-PORT-OF-DISCHARGE     PIC X(5).
           05  QUOO-FILLER          PIC X(30).
