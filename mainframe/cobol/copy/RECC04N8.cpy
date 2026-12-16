      * ==================================================================
      * COPYBOOK : RECC04N8 - LEVANT CARGO RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECC04N8.
           05  RECC-REC-TYPE        PIC X(2).
           05  RECC-RECOVERY-NO           PIC X(12).
           05  RECC-CARGO-REF             PIC X(16).
           05  RECC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECC-APPROVED-FLAG         PIC X.
           05  RECC-PRIORITY              PIC S9(9) COMP.
           05  RECC-EXPIRY-DATE           PIC 9(8).
           05  RECC-EXPIRY-DATE-R REDEFINES RECC-EXPIRY-DATE.
               10  RECC-YYYY  PIC 9(4).
               10  RECC-MM    PIC 99.
               10  RECC-DD    PIC 99.
           05  RECC-COUNTRY-CODE          PIC X(2).
           05  RECC-UPDATED-TS            PIC X(26).
           05  RECC-LIEN-FLAG             PIC X.
           05  RECC-VESSEL-NAME           PIC X(40).
           05  RECC-CANCELLED-FLAG        PIC X.
           05  RECC-CURRENCY-CODE         PIC X(3).
           05  RECC-CREATED-TS            PIC X(26).
           05  RECC-PORT-OF-LOADING       PIC X(5).
           05  RECC-FILLER          PIC X(36).
