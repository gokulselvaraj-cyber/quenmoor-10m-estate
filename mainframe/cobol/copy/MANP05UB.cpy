      * ==================================================================
      * COPYBOOK : MANP05UB - APAC1PROJECT MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANP05UB.
           05  MANP-REC-TYPE        PIC X(2).
           05  MANP-MANIFEST-NO           PIC X(12).
           05  MANP-PROJECT-REF           PIC X(10).
           05  MANP-CREATED-BY            PIC X(12).
           05  MANP-PORT-OF-DISCHARGE     PIC X(5).
           05  MANP-TREATY-REF            PIC X(12).
           05  MANP-STATUS-CODE           PIC X(3).
           05  MANP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  MANP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  MANP-SETTLEMENT-DATE       PIC 9(8).
           05  MANP-SETTLEMENT-DATE-R REDEFINES MANP-SETTLEMENT-DATE.
               10  MANP-YYYY  PIC 9(4).
               10  MANP-MM    PIC 99.
               10  MANP-DD    PIC 99.
           05  MANP-FILLER          PIC X(27).
