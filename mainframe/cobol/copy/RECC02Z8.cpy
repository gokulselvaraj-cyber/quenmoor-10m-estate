      * ==================================================================
      * COPYBOOK : RECC02Z8 - IBERIA CARGO RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECC02Z8.
           05  RECC-REC-TYPE        PIC X(2).
           05  RECC-RECOVERY-NO           PIC X(12).
           05  RECC-CARGO-REF             PIC X(16).
           05  RECC-APPROVED-FLAG         PIC X.
           05  RECC-LINE-COUNT            PIC S9(9) COMP.
           05  RECC-QUANTITY              PIC S9(9) COMP.
           05  RECC-STATUS-CODE           PIC X(3).
           05  RECC-SETTLEMENT-DATE       PIC 9(8).
           05  RECC-SETTLEMENT-DATE-R REDEFINES RECC-SETTLEMENT-DATE.
               10  RECC-YYYY  PIC 9(4).
               10  RECC-MM    PIC 99.
               10  RECC-DD    PIC 99.
           05  RECC-VOYAGE-REF            PIC X(16).
           05  RECC-UPDATED-TS            PIC X(26).
           05  RECC-PORT-OF-LOADING       PIC X(5).
           05  RECC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECC-BROKER-REF            PIC X(14).
           05  RECC-VESSEL-NAME           PIC X(40).
           05  RECC-FILLER          PIC X(36).
