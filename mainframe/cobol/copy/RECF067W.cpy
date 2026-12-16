      * ==================================================================
      * COPYBOOK : RECF067W - AMER1FLEET RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECF067W.
           05  RECF-REC-TYPE        PIC X(2).
           05  RECF-RECOVERY-NO           PIC X(12).
           05  RECF-FLEET-REF             PIC X(16).
           05  RECF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECF-LIEN-FLAG             PIC X.
           05  RECF-INSURED-NAME          PIC X(60).
           05  RECF-SURVEYOR-REF          PIC X(12).
           05  RECF-TREATY-REF            PIC X(12).
           05  RECF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECF-APPROVED-FLAG         PIC X.
           05  RECF-PORT-OF-LOADING       PIC X(5).
           05  RECF-EXPIRY-DATE           PIC 9(8).
           05  RECF-EXPIRY-DATE-R REDEFINES RECF-EXPIRY-DATE.
               10  RECF-YYYY  PIC 9(4).
               10  RECF-MM    PIC 99.
               10  RECF-DD    PIC 99.
           05  RECF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECF-FILLER          PIC X(36).
