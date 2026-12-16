      * ==================================================================
      * COPYBOOK : INSS00AM - STORAGE INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSS00AM.
           05  INSS-REC-TYPE        PIC X(2).
           05  INSS-INSPECTION-NO         PIC X(12).
           05  INSS-STORAGE-REF           PIC X(16).
           05  INSS-VESSEL-NAME           PIC X(40).
           05  INSS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSS-REMARKS               PIC X(120).
           05  INSS-EFFECTIVE-DATE        PIC 9(8).
           05  INSS-EFFECTIVE-DATE-R REDEFINES INSS-EFFECTIVE-DATE.
               10  INSS-YYYY  PIC 9(4).
               10  INSS-MM    PIC 99.
               10  INSS-DD    PIC 99.
           05  INSS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSS-TREATY-REF            PIC X(12).
           05  INSS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSS-CARGO-CLASS           PIC X(4).
           05  INSS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSS-CREATED-TS            PIC X(26).
           05  INSS-FILLER          PIC X(38).
