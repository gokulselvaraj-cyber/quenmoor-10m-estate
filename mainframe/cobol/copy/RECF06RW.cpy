      * ==================================================================
      * COPYBOOK : RECF06RW - NORDIC1FLEET RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECF06RW.
           05  RECF-REC-TYPE        PIC X(2).
           05  RECF-RECOVERY-NO           PIC X(12).
           05  RECF-FLEET-REF             PIC X(16).
           05  RECF-EXPIRY-DATE           PIC 9(8).
           05  RECF-EXPIRY-DATE-R REDEFINES RECF-EXPIRY-DATE.
               10  RECF-YYYY  PIC 9(4).
               10  RECF-MM    PIC 99.
               10  RECF-DD    PIC 99.
           05  RECF-QUANTITY              PIC S9(9) COMP.
           05  RECF-CANCELLED-FLAG        PIC X.
           05  RECF-PORT-OF-LOADING       PIC X(5).
           05  RECF-SETTLEMENT-DATE       PIC 9(8).
           05  RECF-SETTLEMENT-DATE-R REDEFINES RECF-SETTLEMENT-DATE.
               10  RECF-YYYY  PIC 9(4).
               10  RECF-MM    PIC 99.
               10  RECF-DD    PIC 99.
           05  RECF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECF-LINE-COUNT            PIC S9(9) COMP.
           05  RECF-CREATED-BY            PIC X(12).
           05  RECF-PERIL-CODE            PIC X(4).
           05  RECF-SURVEYOR-REF          PIC X(12).
           05  RECF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECF-FILLER          PIC X(36).
