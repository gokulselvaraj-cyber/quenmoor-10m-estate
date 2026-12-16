      * ==================================================================
      * COPYBOOK : PORL06B2 - AMER1LIABILITY PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORL06B2.
           05  PORL-REC-TYPE        PIC X(2).
           05  PORL-PORT-NO               PIC X(12).
           05  PORL-LIABILITY-REF         PIC X(16).
           05  PORL-PRIORITY              PIC S9(9) COMP.
           05  PORL-PORT-OF-LOADING       PIC X(5).
           05  PORL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PORL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PORL-EFFECTIVE-DATE        PIC 9(8).
           05  PORL-EFFECTIVE-DATE-R REDEFINES PORL-EFFECTIVE-DATE.
               10  PORL-YYYY  PIC 9(4).
               10  PORL-MM    PIC 99.
               10  PORL-DD    PIC 99.
           05  PORL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PORL-QUANTITY              PIC S9(9) COMP.
           05  PORL-VESSEL-NAME           PIC X(40).
           05  PORL-UPDATED-TS            PIC X(26).
           05  PORL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORL-CREATED-TS            PIC X(26).
           05  PORL-FILLER          PIC X(30).
