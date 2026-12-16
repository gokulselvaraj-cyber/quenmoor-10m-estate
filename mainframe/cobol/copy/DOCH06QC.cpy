      * ==================================================================
      * COPYBOOK : DOCH06QC - NORDIC1HULL DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCH06QC.
           05  DOCH-REC-TYPE        PIC X(2).
           05  DOCH-DOCUMENT-NO           PIC X(12).
           05  DOCH-HULL-REF              PIC X(10).
           05  DOCH-LINE-COUNT            PIC S9(9) COMP.
           05  DOCH-PORT-OF-LOADING       PIC X(5).
           05  DOCH-CARGO-CLASS           PIC X(4).
           05  DOCH-UPDATED-TS            PIC X(26).
           05  DOCH-PRIORITY              PIC S9(9) COMP.
           05  DOCH-COUNTRY-CODE          PIC X(2).
           05  DOCH-TREATY-REF            PIC X(12).
           05  DOCH-SETTLEMENT-DATE       PIC 9(8).
           05  DOCH-SETTLEMENT-DATE-R REDEFINES DOCH-SETTLEMENT-DATE.
               10  DOCH-YYYY  PIC 9(4).
               10  DOCH-MM    PIC 99.
               10  DOCH-DD    PIC 99.
           05  DOCH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DOCH-SURVEYOR-REF          PIC X(12).
           05  DOCH-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCH-FILLER          PIC X(28).
