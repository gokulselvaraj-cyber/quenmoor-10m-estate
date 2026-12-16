      * ==================================================================
      * COPYBOOK : INST01JM - APAC TRANSIT INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INST01JM.
           05  INST-REC-TYPE        PIC X(2).
           05  INST-INSPECTION-NO         PIC X(12).
           05  INST-TRANSIT-REF           PIC X(16).
           05  INST-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INST-INSURED-NAME          PIC X(60).
           05  INST-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INST-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INST-CARGO-CLASS           PIC X(4).
           05  INST-LIEN-FLAG             PIC X.
           05  INST-PRIORITY              PIC S9(9) COMP.
           05  INST-EXPIRY-DATE           PIC 9(8).
           05  INST-EXPIRY-DATE-R REDEFINES INST-EXPIRY-DATE.
               10  INST-YYYY  PIC 9(4).
               10  INST-MM    PIC 99.
               10  INST-DD    PIC 99.
           05  INST-REMARKS               PIC X(120).
           05  INST-FILLER          PIC X(26).
