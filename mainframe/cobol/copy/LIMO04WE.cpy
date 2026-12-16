      * ==================================================================
      * COPYBOOK : LIMO04WE - LEVANT OFFSHORE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMO04WE.
           05  LIMO-REC-TYPE        PIC X(2).
           05  LIMO-LIMIT-NO              PIC X(12).
           05  LIMO-OFFSHORE-REF          PIC X(16).
           05  LIMO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LIMO-UPDATED-TS            PIC X(26).
           05  LIMO-CURRENCY-CODE         PIC X(3).
           05  LIMO-APPROVED-FLAG         PIC X.
           05  LIMO-CANCELLED-FLAG        PIC X.
           05  LIMO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  LIMO-CARGO-CLASS           PIC X(4).
           05  LIMO-QUANTITY              PIC S9(9) COMP.
           05  LIMO-INSURED-NAME          PIC X(60).
           05  LIMO-PORT-OF-LOADING       PIC X(5).
           05  LIMO-LINE-COUNT            PIC S9(9) COMP.
           05  LIMO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LIMO-FILLER          PIC X(30).
