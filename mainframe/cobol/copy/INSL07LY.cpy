      * ==================================================================
      * COPYBOOK : INSL07LY - IBERIA1LIABILITY INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSL07LY.
           05  INSL-REC-TYPE        PIC X(2).
           05  INSL-INSPECTION-NO         PIC X(12).
           05  INSL-LIABILITY-REF         PIC X(10).
           05  INSL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSL-COUNTRY-CODE          PIC X(2).
           05  INSL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSL-CREATED-TS            PIC X(26).
           05  INSL-EXPIRY-DATE           PIC 9(8).
           05  INSL-EXPIRY-DATE-R REDEFINES INSL-EXPIRY-DATE.
               10  INSL-YYYY  PIC 9(4).
               10  INSL-MM    PIC 99.
               10  INSL-DD    PIC 99.
           05  INSL-PORT-OF-LOADING       PIC X(5).
           05  INSL-FILLER          PIC X(38).
