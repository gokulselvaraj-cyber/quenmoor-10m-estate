      * ==================================================================
      * COPYBOOK : BORL0879 - GULF1LIABILITY BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORL0879.
           05  BORL-REC-TYPE        PIC X(2).
           05  BORL-BORDEREAU-NO          PIC X(12).
           05  BORL-LIABILITY-REF         PIC X(16).
           05  BORL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BORL-SURVEYOR-REF          PIC X(12).
           05  BORL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORL-EXPIRY-DATE           PIC 9(8).
           05  BORL-EXPIRY-DATE-R REDEFINES BORL-EXPIRY-DATE.
               10  BORL-YYYY  PIC 9(4).
               10  BORL-MM    PIC 99.
               10  BORL-DD    PIC 99.
           05  BORL-COUNTRY-CODE          PIC X(2).
           05  BORL-INSURED-NAME          PIC X(60).
           05  BORL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BORL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BORL-VESSEL-NAME           PIC X(40).
           05  BORL-CURRENCY-CODE         PIC X(3).
           05  BORL-FILLER          PIC X(37).
