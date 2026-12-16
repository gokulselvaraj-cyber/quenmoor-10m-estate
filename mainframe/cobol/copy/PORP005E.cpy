      * ==================================================================
      * COPYBOOK : PORP005E - PROJECT PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORP005E.
           05  PORP-REC-TYPE        PIC X(2).
           05  PORP-PORT-NO               PIC X(12).
           05  PORP-PROJECT-REF           PIC X(12).
           05  PORP-PRIORITY              PIC S9(9) COMP.
           05  PORP-BROKER-REF            PIC X(14).
           05  PORP-EFFECTIVE-DATE        PIC 9(8).
           05  PORP-EFFECTIVE-DATE-R REDEFINES PORP-EFFECTIVE-DATE.
               10  PORP-YYYY  PIC 9(4).
               10  PORP-MM    PIC 99.
               10  PORP-DD    PIC 99.
           05  PORP-QUANTITY              PIC S9(9) COMP.
           05  PORP-REMARKS               PIC X(120).
           05  PORP-COUNTRY-CODE          PIC X(2).
           05  PORP-PORT-OF-LOADING       PIC X(5).
           05  PORP-SETTLEMENT-DATE       PIC 9(8).
           05  PORP-SETTLEMENT-DATE-R REDEFINES PORP-SETTLEMENT-DATE.
               10  PORP-YYYY  PIC 9(4).
               10  PORP-MM    PIC 99.
               10  PORP-DD    PIC 99.
           05  PORP-INSURED-NAME          PIC X(60).
           05  PORP-TREATY-REF            PIC X(12).
           05  PORP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PORP-FILLER          PIC X(18).
