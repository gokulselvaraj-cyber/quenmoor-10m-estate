      * ==================================================================
      * COPYBOOK : ACCS06FA - AMER1STORAGE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCS06FA.
           05  ACCS-REC-TYPE        PIC X(2).
           05  ACCS-ACCUMULATION-NO       PIC X(12).
           05  ACCS-STORAGE-REF           PIC X(12).
           05  ACCS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ACCS-SETTLEMENT-DATE       PIC 9(8).
           05  ACCS-SETTLEMENT-DATE-R REDEFINES ACCS-SETTLEMENT-DATE.
               10  ACCS-YYYY  PIC 9(4).
               10  ACCS-MM    PIC 99.
               10  ACCS-DD    PIC 99.
           05  ACCS-VOYAGE-REF            PIC X(16).
           05  ACCS-CREATED-BY            PIC X(12).
           05  ACCS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ACCS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCS-PERIL-CODE            PIC X(4).
           05  ACCS-FILLER          PIC X(38).
