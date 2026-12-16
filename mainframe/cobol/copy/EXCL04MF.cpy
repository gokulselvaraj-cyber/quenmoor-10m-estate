      * ==================================================================
      * COPYBOOK : EXCL04MF - LEVANT LIABILITY EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCL04MF.
           05  EXCL-REC-TYPE        PIC X(2).
           05  EXCL-EXCESS-NO             PIC X(12).
           05  EXCL-LIABILITY-REF         PIC X(12).
           05  EXCL-QUANTITY              PIC S9(9) COMP.
           05  EXCL-CREATED-TS            PIC X(26).
           05  EXCL-CREATED-BY            PIC X(12).
           05  EXCL-PORT-OF-LOADING       PIC X(5).
           05  EXCL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCL-BROKER-REF            PIC X(14).
           05  EXCL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCL-CURRENCY-CODE         PIC X(3).
           05  EXCL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCL-SURVEYOR-REF          PIC X(12).
           05  EXCL-FILLER          PIC X(31).
