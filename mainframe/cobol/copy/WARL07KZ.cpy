      * ==================================================================
      * COPYBOOK : WARL07KZ - IBERIA1LIABILITY WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARL07KZ.
           05  WARL-REC-TYPE        PIC X(2).
           05  WARL-WARRANTY-NO           PIC X(12).
           05  WARL-LIABILITY-REF         PIC X(16).
           05  WARL-EFFECTIVE-DATE        PIC 9(8).
           05  WARL-EFFECTIVE-DATE-R REDEFINES WARL-EFFECTIVE-DATE.
               10  WARL-YYYY  PIC 9(4).
               10  WARL-MM    PIC 99.
               10  WARL-DD    PIC 99.
           05  WARL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  WARL-STATUS-CODE           PIC X(3).
           05  WARL-APPROVED-FLAG         PIC X.
           05  WARL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  WARL-CONTACT-EMAIL         PIC X(80).
           05  WARL-VOYAGE-REF            PIC X(16).
           05  WARL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  WARL-REMARKS               PIC X(120).
           05  WARL-EXPIRY-DATE           PIC 9(8).
           05  WARL-EXPIRY-DATE-R REDEFINES WARL-EXPIRY-DATE.
               10  WARL-YYYY  PIC 9(4).
               10  WARL-MM    PIC 99.
               10  WARL-DD    PIC 99.
           05  WARL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  WARL-FILLER          PIC X(27).
