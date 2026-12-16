      * ==================================================================
      * COPYBOOK : INCO04XP - LEVANT OFFSHORE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCO04XP.
           05  INCO-REC-TYPE        PIC X(2).
           05  INCO-INCIDENT-NO           PIC X(12).
           05  INCO-OFFSHORE-REF          PIC X(12).
           05  INCO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCO-CREATED-BY            PIC X(12).
           05  INCO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INCO-SURVEYOR-REF          PIC X(12).
           05  INCO-EXPIRY-DATE           PIC 9(8).
           05  INCO-EXPIRY-DATE-R REDEFINES INCO-EXPIRY-DATE.
               10  INCO-YYYY  PIC 9(4).
               10  INCO-MM    PIC 99.
               10  INCO-DD    PIC 99.
           05  INCO-VOYAGE-REF            PIC X(16).
           05  INCO-VESSEL-NAME           PIC X(40).
           05  INCO-CARGO-CLASS           PIC X(4).
           05  INCO-CURRENCY-CODE         PIC X(3).
           05  INCO-QUANTITY              PIC S9(9) COMP.
           05  INCO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCO-FILLER          PIC X(29).
