      * ==================================================================
      * COPYBOOK : SETC04W3 - LEVANT CARGO SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETC04W3.
           05  SETC-REC-TYPE        PIC X(2).
           05  SETC-SETTLEMENT-NO         PIC X(12).
           05  SETC-CARGO-REF             PIC X(12).
           05  SETC-PRIORITY              PIC S9(9) COMP.
           05  SETC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETC-APPROVED-FLAG         PIC X.
           05  SETC-UPDATED-TS            PIC X(26).
           05  SETC-EXPIRY-DATE           PIC 9(8).
           05  SETC-EXPIRY-DATE-R REDEFINES SETC-EXPIRY-DATE.
               10  SETC-YYYY  PIC 9(4).
               10  SETC-MM    PIC 99.
               10  SETC-DD    PIC 99.
           05  SETC-VOYAGE-REF            PIC X(16).
           05  SETC-VESSEL-NAME           PIC X(40).
           05  SETC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SETC-SURVEYOR-REF          PIC X(12).
           05  SETC-PORT-OF-LOADING       PIC X(5).
           05  SETC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SETC-FILLER          PIC X(19).
