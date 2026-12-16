      * ==================================================================
      * COPYBOOK : INVI06O3 - NORDIC1INLAND INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVI06O3.
           05  INVI-REC-TYPE        PIC X(2).
           05  INVI-INVOICE-NO            PIC X(12).
           05  INVI-INLAND-REF            PIC X(12).
           05  INVI-PERIL-CODE            PIC X(4).
           05  INVI-SETTLEMENT-DATE       PIC 9(8).
           05  INVI-SETTLEMENT-DATE-R REDEFINES INVI-SETTLEMENT-DATE.
               10  INVI-YYYY  PIC 9(4).
               10  INVI-MM    PIC 99.
               10  INVI-DD    PIC 99.
           05  INVI-INSURED-NAME          PIC X(60).
           05  INVI-VOYAGE-REF            PIC X(16).
           05  INVI-BROKER-REF            PIC X(14).
           05  INVI-SURVEYOR-REF          PIC X(12).
           05  INVI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INVI-FILLER          PIC X(19).
