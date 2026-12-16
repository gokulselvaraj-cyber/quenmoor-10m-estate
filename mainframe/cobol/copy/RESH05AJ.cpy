      * ==================================================================
      * COPYBOOK : RESH05AJ - EMEA1HULL RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESH05AJ.
           05  RESH-REC-TYPE        PIC X(2).
           05  RESH-RESERVE-NO            PIC X(12).
           05  RESH-HULL-REF              PIC X(12).
           05  RESH-EFFECTIVE-DATE        PIC 9(8).
           05  RESH-EFFECTIVE-DATE-R REDEFINES RESH-EFFECTIVE-DATE.
               10  RESH-YYYY  PIC 9(4).
               10  RESH-MM    PIC 99.
               10  RESH-DD    PIC 99.
           05  RESH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RESH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESH-QUANTITY              PIC S9(9) COMP.
           05  RESH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RESH-CANCELLED-FLAG        PIC X.
           05  RESH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RESH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RESH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RESH-PERIL-CODE            PIC X(4).
           05  RESH-SETTLEMENT-DATE       PIC 9(8).
           05  RESH-SETTLEMENT-DATE-R REDEFINES RESH-SETTLEMENT-DATE.
               10  RESH-YYYY  PIC 9(4).
               10  RESH-MM    PIC 99.
               10  RESH-DD    PIC 99.
           05  RESH-FILLER          PIC X(35).
