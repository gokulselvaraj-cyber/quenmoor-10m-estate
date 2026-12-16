      * ==================================================================
      * COPYBOOK : JOUR00UQ - EMEA REINSURANCE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUR00UQ.
           05  JOUR-REC-TYPE        PIC X(2).
           05  JOUR-JOURNAL-NO            PIC X(12).
           05  JOUR-REINSURANCE-REF       PIC X(16).
           05  JOUR-CURRENCY-CODE         PIC X(3).
           05  JOUR-QUANTITY              PIC S9(9) COMP.
           05  JOUR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUR-UPDATED-TS            PIC X(26).
           05  JOUR-CARGO-CLASS           PIC X(4).
           05  JOUR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  JOUR-VOYAGE-REF            PIC X(16).
           05  JOUR-LIEN-FLAG             PIC X.
           05  JOUR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  JOUR-TREATY-REF            PIC X(12).
           05  JOUR-CREATED-TS            PIC X(26).
           05  JOUR-FILLER          PIC X(18).
