      * ==================================================================
      * COPYBOOK : ACCS00BA - STORAGE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCS00BA.
           05  ACCS-REC-TYPE        PIC X(2).
           05  ACCS-ACCUMULATION-NO       PIC X(12).
           05  ACCS-STORAGE-REF           PIC X(12).
           05  ACCS-INSURED-NAME          PIC X(60).
           05  ACCS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ACCS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ACCS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ACCS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCS-PERIL-CODE            PIC X(4).
           05  ACCS-COUNTRY-CODE          PIC X(2).
           05  ACCS-FILLER          PIC X(38).
