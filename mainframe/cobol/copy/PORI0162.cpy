      * ==================================================================
      * COPYBOOK : PORI0162 - APAC INLAND PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORI0162.
           05  PORI-REC-TYPE        PIC X(2).
           05  PORI-PORT-NO               PIC X(12).
           05  PORI-INLAND-REF            PIC X(16).
           05  PORI-CREATED-TS            PIC X(26).
           05  PORI-CARGO-CLASS           PIC X(4).
           05  PORI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PORI-CONTACT-EMAIL         PIC X(80).
           05  PORI-CREATED-BY            PIC X(12).
           05  PORI-SETTLEMENT-DATE       PIC 9(8).
           05  PORI-SETTLEMENT-DATE-R REDEFINES PORI-SETTLEMENT-DATE.
               10  PORI-YYYY  PIC 9(4).
               10  PORI-MM    PIC 99.
               10  PORI-DD    PIC 99.
           05  PORI-UPDATED-TS            PIC X(26).
           05  PORI-INSURED-NAME          PIC X(60).
           05  PORI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORI-PERIL-CODE            PIC X(4).
           05  PORI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PORI-PRIORITY              PIC S9(9) COMP.
           05  PORI-FILLER          PIC X(18).
