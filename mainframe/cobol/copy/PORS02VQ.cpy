      * ==================================================================
      * COPYBOOK : PORS02VQ - IBERIA STORAGE PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORS02VQ.
           05  PORS-REC-TYPE        PIC X(2).
           05  PORS-PORT-NO               PIC X(12).
           05  PORS-STORAGE-REF           PIC X(16).
           05  PORS-QUANTITY              PIC S9(9) COMP.
           05  PORS-EXPIRY-DATE           PIC 9(8).
           05  PORS-EXPIRY-DATE-R REDEFINES PORS-EXPIRY-DATE.
               10  PORS-YYYY  PIC 9(4).
               10  PORS-MM    PIC 99.
               10  PORS-DD    PIC 99.
           05  PORS-PORT-OF-DISCHARGE     PIC X(5).
           05  PORS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PORS-CANCELLED-FLAG        PIC X.
           05  PORS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PORS-SETTLEMENT-DATE       PIC 9(8).
           05  PORS-SETTLEMENT-DATE-R REDEFINES PORS-SETTLEMENT-DATE.
               10  PORS-YYYY  PIC 9(4).
               10  PORS-MM    PIC 99.
               10  PORS-DD    PIC 99.
           05  PORS-FILLER          PIC X(30).
