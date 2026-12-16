      * ==================================================================
      * COPYBOOK : WART036N - IBERIA TRANSIT WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WART036N.
           05  WART-REC-TYPE        PIC X(2).
           05  WART-WARRANTY-NO           PIC X(12).
           05  WART-TRANSIT-REF           PIC X(16).
           05  WART-UPDATED-TS            PIC X(26).
           05  WART-SURVEYOR-REF          PIC X(12).
           05  WART-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  WART-SETTLEMENT-DATE       PIC 9(8).
           05  WART-SETTLEMENT-DATE-R REDEFINES WART-SETTLEMENT-DATE.
               10  WART-YYYY  PIC 9(4).
               10  WART-MM    PIC 99.
               10  WART-DD    PIC 99.
           05  WART-LIEN-FLAG             PIC X.
           05  WART-PRIORITY              PIC S9(9) COMP.
           05  WART-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  WART-CREATED-BY            PIC X(12).
           05  WART-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  WART-FILLER          PIC X(39).
