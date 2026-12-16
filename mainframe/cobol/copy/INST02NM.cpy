      * ==================================================================
      * COPYBOOK : INST02NM - NORDIC TRANSIT INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INST02NM.
           05  INST-REC-TYPE        PIC X(2).
           05  INST-INSPECTION-NO         PIC X(12).
           05  INST-TRANSIT-REF           PIC X(12).
           05  INST-UPDATED-TS            PIC X(26).
           05  INST-LINE-COUNT            PIC S9(9) COMP.
           05  INST-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INST-STATUS-CODE           PIC X(3).
           05  INST-EXPIRY-DATE           PIC 9(8).
           05  INST-EXPIRY-DATE-R REDEFINES INST-EXPIRY-DATE.
               10  INST-YYYY  PIC 9(4).
               10  INST-MM    PIC 99.
               10  INST-DD    PIC 99.
           05  INST-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INST-CANCELLED-FLAG        PIC X.
           05  INST-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INST-FILLER          PIC X(26).
