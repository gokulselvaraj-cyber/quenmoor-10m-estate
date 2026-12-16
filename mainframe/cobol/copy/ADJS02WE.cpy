      * ==================================================================
      * COPYBOOK : ADJS02WE - IBERIA STORAGE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJS02WE.
           05  ADJS-REC-TYPE        PIC X(2).
           05  ADJS-ADJUSTER-NO           PIC X(12).
           05  ADJS-STORAGE-REF           PIC X(16).
           05  ADJS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ADJS-QUANTITY              PIC S9(9) COMP.
           05  ADJS-SETTLEMENT-DATE       PIC 9(8).
           05  ADJS-SETTLEMENT-DATE-R REDEFINES ADJS-SETTLEMENT-DATE.
               10  ADJS-YYYY  PIC 9(4).
               10  ADJS-MM    PIC 99.
               10  ADJS-DD    PIC 99.
           05  ADJS-TREATY-REF            PIC X(12).
           05  ADJS-CREATED-TS            PIC X(26).
           05  ADJS-APPROVED-FLAG         PIC X.
           05  ADJS-PORT-OF-DISCHARGE     PIC X(5).
           05  ADJS-CURRENCY-CODE         PIC X(3).
           05  ADJS-STATUS-CODE           PIC X(3).
           05  ADJS-VOYAGE-REF            PIC X(16).
           05  ADJS-REMARKS               PIC X(120).
           05  ADJS-FILLER          PIC X(30).
