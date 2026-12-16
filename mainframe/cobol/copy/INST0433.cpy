      * ==================================================================
      * COPYBOOK : INST0433 - BALTIC TRANSIT INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INST0433.
           05  INST-REC-TYPE        PIC X(2).
           05  INST-INSURED-NO            PIC X(12).
           05  INST-TRANSIT-REF           PIC X(16).
           05  INST-UPDATED-TS            PIC X(26).
           05  INST-LIEN-FLAG             PIC X.
           05  INST-EXPIRY-DATE           PIC 9(8).
           05  INST-EXPIRY-DATE-R REDEFINES INST-EXPIRY-DATE.
               10  INST-YYYY  PIC 9(4).
               10  INST-MM    PIC 99.
               10  INST-DD    PIC 99.
           05  INST-CANCELLED-FLAG        PIC X.
           05  INST-STATUS-CODE           PIC X(3).
           05  INST-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INST-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INST-CURRENCY-CODE         PIC X(3).
           05  INST-CARGO-CLASS           PIC X(4).
           05  INST-FILLER          PIC X(31).
