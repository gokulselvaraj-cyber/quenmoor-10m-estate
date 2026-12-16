      * ==================================================================
      * COPYBOOK : EXCH0123 - EMEA HULL EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCH0123.
           05  EXCH-REC-TYPE        PIC X(2).
           05  EXCH-EXCESS-NO             PIC X(12).
           05  EXCH-HULL-REF              PIC X(16).
           05  EXCH-CANCELLED-FLAG        PIC X.
           05  EXCH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCH-SETTLEMENT-DATE       PIC 9(8).
           05  EXCH-SETTLEMENT-DATE-R REDEFINES EXCH-SETTLEMENT-DATE.
               10  EXCH-YYYY  PIC 9(4).
               10  EXCH-MM    PIC 99.
               10  EXCH-DD    PIC 99.
           05  EXCH-INSURED-NAME          PIC X(60).
           05  EXCH-VESSEL-NAME           PIC X(40).
           05  EXCH-COUNTRY-CODE          PIC X(2).
           05  EXCH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCH-FILLER          PIC X(19).
