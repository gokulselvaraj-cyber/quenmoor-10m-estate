      * ==================================================================
      * COPYBOOK : RESM0487 - BALTIC MARINE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESM0487.
           05  RESM-REC-TYPE        PIC X(2).
           05  RESM-RESERVE-NO            PIC X(12).
           05  RESM-MARINE-REF            PIC X(16).
           05  RESM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RESM-UPDATED-TS            PIC X(26).
           05  RESM-CANCELLED-FLAG        PIC X.
           05  RESM-TREATY-REF            PIC X(12).
           05  RESM-PORT-OF-DISCHARGE     PIC X(5).
           05  RESM-SURVEYOR-REF          PIC X(12).
           05  RESM-QUANTITY              PIC S9(9) COMP.
           05  RESM-STATUS-CODE           PIC X(3).
           05  RESM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RESM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RESM-PERIL-CODE            PIC X(4).
           05  RESM-EXPIRY-DATE           PIC 9(8).
           05  RESM-EXPIRY-DATE-R REDEFINES RESM-EXPIRY-DATE.
               10  RESM-YYYY  PIC 9(4).
               10  RESM-MM    PIC 99.
               10  RESM-DD    PIC 99.
           05  RESM-FILLER          PIC X(23).
