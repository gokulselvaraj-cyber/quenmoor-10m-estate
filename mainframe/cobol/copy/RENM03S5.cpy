      * ==================================================================
      * COPYBOOK : RENM03S5 - GULF MARINE RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENM03S5.
           05  RENM-REC-TYPE        PIC X(2).
           05  RENM-RENEWAL-NO            PIC X(12).
           05  RENM-MARINE-REF            PIC X(12).
           05  RENM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RENM-LINE-COUNT            PIC S9(9) COMP.
           05  RENM-EXPIRY-DATE           PIC 9(8).
           05  RENM-EXPIRY-DATE-R REDEFINES RENM-EXPIRY-DATE.
               10  RENM-YYYY  PIC 9(4).
               10  RENM-MM    PIC 99.
               10  RENM-DD    PIC 99.
           05  RENM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RENM-STATUS-CODE           PIC X(3).
           05  RENM-PORT-OF-DISCHARGE     PIC X(5).
           05  RENM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RENM-QUANTITY              PIC S9(9) COMP.
           05  RENM-FILLER          PIC X(21).
