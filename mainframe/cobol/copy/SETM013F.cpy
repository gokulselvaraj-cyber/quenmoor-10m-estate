      * ==================================================================
      * COPYBOOK : SETM013F - EMEA MARINE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETM013F.
           05  SETM-REC-TYPE        PIC X(2).
           05  SETM-SETTLEMENT-NO         PIC X(12).
           05  SETM-MARINE-REF            PIC X(16).
           05  SETM-STATUS-CODE           PIC X(3).
           05  SETM-SURVEYOR-REF          PIC X(12).
           05  SETM-APPROVED-FLAG         PIC X.
           05  SETM-SETTLEMENT-DATE       PIC 9(8).
           05  SETM-SETTLEMENT-DATE-R REDEFINES SETM-SETTLEMENT-DATE.
               10  SETM-YYYY  PIC 9(4).
               10  SETM-MM    PIC 99.
               10  SETM-DD    PIC 99.
           05  SETM-VESSEL-NAME           PIC X(40).
           05  SETM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SETM-CREATED-BY            PIC X(12).
           05  SETM-LINE-COUNT            PIC S9(9) COMP.
           05  SETM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SETM-EXPIRY-DATE           PIC 9(8).
           05  SETM-EXPIRY-DATE-R REDEFINES SETM-EXPIRY-DATE.
               10  SETM-YYYY  PIC 9(4).
               10  SETM-MM    PIC 99.
               10  SETM-DD    PIC 99.
           05  SETM-FILLER          PIC X(19).
