      * ==================================================================
      * COPYBOOK : INSS06Q3 - NORDIC1STORAGE INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSS06Q3.
           05  INSS-REC-TYPE        PIC X(2).
           05  INSS-INSURED-NO            PIC X(12).
           05  INSS-STORAGE-REF           PIC X(16).
           05  INSS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSS-UPDATED-TS            PIC X(26).
           05  INSS-TREATY-REF            PIC X(12).
           05  INSS-PORT-OF-LOADING       PIC X(5).
           05  INSS-CARGO-CLASS           PIC X(4).
           05  INSS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSS-CONTACT-EMAIL         PIC X(80).
           05  INSS-CURRENCY-CODE         PIC X(3).
           05  INSS-INSURED-NAME          PIC X(60).
           05  INSS-SETTLEMENT-DATE       PIC 9(8).
           05  INSS-SETTLEMENT-DATE-R REDEFINES INSS-SETTLEMENT-DATE.
               10  INSS-YYYY  PIC 9(4).
               10  INSS-MM    PIC 99.
               10  INSS-DD    PIC 99.
           05  INSS-FILLER          PIC X(19).
