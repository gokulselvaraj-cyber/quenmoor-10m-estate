      * ==================================================================
      * COPYBOOK : ALLL07MY - IBERIA1LIABILITY ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLL07MY.
           05  ALLL-REC-TYPE        PIC X(2).
           05  ALLL-ALLOCATION-NO         PIC X(12).
           05  ALLL-LIABILITY-REF         PIC X(12).
           05  ALLL-PORT-OF-LOADING       PIC X(5).
           05  ALLL-CURRENCY-CODE         PIC X(3).
           05  ALLL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLL-LIEN-FLAG             PIC X.
           05  ALLL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ALLL-SETTLEMENT-DATE       PIC 9(8).
           05  ALLL-SETTLEMENT-DATE-R REDEFINES ALLL-SETTLEMENT-DATE.
               10  ALLL-YYYY  PIC 9(4).
               10  ALLL-MM    PIC 99.
               10  ALLL-DD    PIC 99.
           05  ALLL-CARGO-CLASS           PIC X(4).
           05  ALLL-VESSEL-NAME           PIC X(40).
           05  ALLL-COUNTRY-CODE          PIC X(2).
           05  ALLL-UPDATED-TS            PIC X(26).
           05  ALLL-PRIORITY              PIC S9(9) COMP.
           05  ALLL-TREATY-REF            PIC X(12).
           05  ALLL-FILLER          PIC X(26).
