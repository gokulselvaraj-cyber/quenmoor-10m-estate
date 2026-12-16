      * ==================================================================
      * COPYBOOK : EXCL07HP - IBERIA1LIABILITY EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCL07HP.
           05  EXCL-REC-TYPE        PIC X(2).
           05  EXCL-EXCLUSION-NO          PIC X(12).
           05  EXCL-LIABILITY-REF         PIC X(10).
           05  EXCL-VOYAGE-REF            PIC X(16).
           05  EXCL-TREATY-REF            PIC X(12).
           05  EXCL-CARGO-CLASS           PIC X(4).
           05  EXCL-CREATED-BY            PIC X(12).
           05  EXCL-PORT-OF-LOADING       PIC X(5).
           05  EXCL-INSURED-NAME          PIC X(60).
           05  EXCL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCL-VESSEL-NAME           PIC X(40).
           05  EXCL-EXPIRY-DATE           PIC 9(8).
           05  EXCL-EXPIRY-DATE-R REDEFINES EXCL-EXPIRY-DATE.
               10  EXCL-YYYY  PIC 9(4).
               10  EXCL-MM    PIC 99.
               10  EXCL-DD    PIC 99.
           05  EXCL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCL-STATUS-CODE           PIC X(3).
           05  EXCL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCL-FILLER          PIC X(29).
