      * ==================================================================
      * COPYBOOK : RECB07U8 - GULF1BROKER RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECB07U8.
           05  RECB-REC-TYPE        PIC X(2).
           05  RECB-RECOVERY-NO           PIC X(12).
           05  RECB-BROKER-REF            PIC X(12).
           05  RECB-CREATED-BY            PIC X(12).
           05  RECB-STATUS-CODE           PIC X(3).
           05  RECB-VOYAGE-REF            PIC X(16).
           05  RECB-CURRENCY-CODE         PIC X(3).
           05  RECB-EXPIRY-DATE           PIC 9(8).
           05  RECB-EXPIRY-DATE-R REDEFINES RECB-EXPIRY-DATE.
               10  RECB-YYYY  PIC 9(4).
               10  RECB-MM    PIC 99.
               10  RECB-DD    PIC 99.
           05  RECB-VESSEL-NAME           PIC X(40).
           05  RECB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECB-CARGO-CLASS           PIC X(4).
           05  RECB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECB-FILLER          PIC X(24).
