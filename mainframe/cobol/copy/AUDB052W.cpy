      * ==================================================================
      * COPYBOOK : AUDB052W - EMEA1BROKER AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDB052W.
           05  AUDB-REC-TYPE        PIC X(2).
           05  AUDB-AUDIT-NO              PIC X(12).
           05  AUDB-BROKER-REF            PIC X(12).
           05  AUDB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  AUDB-UPDATED-TS            PIC X(26).
           05  AUDB-SETTLEMENT-DATE       PIC 9(8).
           05  AUDB-SETTLEMENT-DATE-R REDEFINES AUDB-SETTLEMENT-DATE.
               10  AUDB-YYYY  PIC 9(4).
               10  AUDB-MM    PIC 99.
               10  AUDB-DD    PIC 99.
           05  AUDB-EXPIRY-DATE           PIC 9(8).
           05  AUDB-EXPIRY-DATE-R REDEFINES AUDB-EXPIRY-DATE.
               10  AUDB-YYYY  PIC 9(4).
               10  AUDB-MM    PIC 99.
               10  AUDB-DD    PIC 99.
           05  AUDB-VOYAGE-REF            PIC X(16).
           05  AUDB-TREATY-REF            PIC X(12).
           05  AUDB-CREATED-BY            PIC X(12).
           05  AUDB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  AUDB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  AUDB-PORT-OF-LOADING       PIC X(5).
           05  AUDB-INSURED-NAME          PIC X(60).
           05  AUDB-FILLER          PIC X(24).
