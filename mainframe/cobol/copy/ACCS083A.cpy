      * ==================================================================
      * COPYBOOK : ACCS083A - GULF1STORAGE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCS083A.
           05  ACCS-REC-TYPE        PIC X(2).
           05  ACCS-ACCUMULATION-NO       PIC X(12).
           05  ACCS-STORAGE-REF           PIC X(16).
           05  ACCS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ACCS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCS-EFFECTIVE-DATE        PIC 9(8).
           05  ACCS-EFFECTIVE-DATE-R REDEFINES ACCS-EFFECTIVE-DATE.
               10  ACCS-YYYY  PIC 9(4).
               10  ACCS-MM    PIC 99.
               10  ACCS-DD    PIC 99.
           05  ACCS-COUNTRY-CODE          PIC X(2).
           05  ACCS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ACCS-VESSEL-NAME           PIC X(40).
           05  ACCS-UPDATED-TS            PIC X(26).
           05  ACCS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCS-QUANTITY              PIC S9(9) COMP.
           05  ACCS-FILLER          PIC X(38).
