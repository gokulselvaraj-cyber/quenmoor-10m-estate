      * ==================================================================
      * COPYBOOK : BORM07GL - IBERIA1MARINE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORM07GL.
           05  BORM-REC-TYPE        PIC X(2).
           05  BORM-BORDEREAU-NO          PIC X(12).
           05  BORM-MARINE-REF            PIC X(10).
           05  BORM-APPROVED-FLAG         PIC X.
           05  BORM-CANCELLED-FLAG        PIC X.
           05  BORM-PORT-OF-DISCHARGE     PIC X(5).
           05  BORM-TREATY-REF            PIC X(12).
           05  BORM-LIEN-FLAG             PIC X.
           05  BORM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BORM-EXPIRY-DATE           PIC 9(8).
           05  BORM-EXPIRY-DATE-R REDEFINES BORM-EXPIRY-DATE.
               10  BORM-YYYY  PIC 9(4).
               10  BORM-MM    PIC 99.
               10  BORM-DD    PIC 99.
           05  BORM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BORM-SURVEYOR-REF          PIC X(12).
           05  BORM-INSURED-NAME          PIC X(60).
           05  BORM-UPDATED-TS            PIC X(26).
           05  BORM-FILLER          PIC X(37).
