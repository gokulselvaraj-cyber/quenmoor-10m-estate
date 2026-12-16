      * ==================================================================
      * COPYBOOK : INSP020A - AMER PROJECT INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSP020A.
           05  INSP-REC-TYPE        PIC X(2).
           05  INSP-INSPECTION-NO         PIC X(12).
           05  INSP-PROJECT-REF           PIC X(12).
           05  INSP-SETTLEMENT-DATE       PIC 9(8).
           05  INSP-SETTLEMENT-DATE-R REDEFINES INSP-SETTLEMENT-DATE.
               10  INSP-YYYY  PIC 9(4).
               10  INSP-MM    PIC 99.
               10  INSP-DD    PIC 99.
           05  INSP-APPROVED-FLAG         PIC X.
           05  INSP-VOYAGE-REF            PIC X(16).
           05  INSP-CANCELLED-FLAG        PIC X.
           05  INSP-SURVEYOR-REF          PIC X(12).
           05  INSP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSP-LINE-COUNT            PIC S9(9) COMP.
           05  INSP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSP-EXPIRY-DATE           PIC 9(8).
           05  INSP-EXPIRY-DATE-R REDEFINES INSP-EXPIRY-DATE.
               10  INSP-YYYY  PIC 9(4).
               10  INSP-MM    PIC 99.
               10  INSP-DD    PIC 99.
           05  INSP-BROKER-REF            PIC X(14).
           05  INSP-FILLER          PIC X(26).
