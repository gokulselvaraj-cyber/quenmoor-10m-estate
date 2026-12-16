      * ==================================================================
      * COPYBOOK : ACCS04RA - LEVANT STORAGE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCS04RA.
           05  ACCS-REC-TYPE        PIC X(2).
           05  ACCS-ACCUMULATION-NO       PIC X(12).
           05  ACCS-STORAGE-REF           PIC X(16).
           05  ACCS-PORT-OF-LOADING       PIC X(5).
           05  ACCS-INSURED-NAME          PIC X(60).
           05  ACCS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ACCS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ACCS-CREATED-BY            PIC X(12).
           05  ACCS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ACCS-EXPIRY-DATE           PIC 9(8).
           05  ACCS-EXPIRY-DATE-R REDEFINES ACCS-EXPIRY-DATE.
               10  ACCS-YYYY  PIC 9(4).
               10  ACCS-MM    PIC 99.
               10  ACCS-DD    PIC 99.
           05  ACCS-VOYAGE-REF            PIC X(16).
           05  ACCS-STATUS-CODE           PIC X(3).
           05  ACCS-FILLER          PIC X(38).
