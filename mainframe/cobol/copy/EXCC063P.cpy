      * ==================================================================
      * COPYBOOK : EXCC063P - APAC1CARGO EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCC063P.
           05  EXCC-REC-TYPE        PIC X(2).
           05  EXCC-EXCLUSION-NO          PIC X(12).
           05  EXCC-CARGO-REF             PIC X(12).
           05  EXCC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  EXCC-EXPIRY-DATE           PIC 9(8).
           05  EXCC-EXPIRY-DATE-R REDEFINES EXCC-EXPIRY-DATE.
               10  EXCC-YYYY  PIC 9(4).
               10  EXCC-MM    PIC 99.
               10  EXCC-DD    PIC 99.
           05  EXCC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCC-VESSEL-NAME           PIC X(40).
           05  EXCC-PRIORITY              PIC S9(9) COMP.
           05  EXCC-VOYAGE-REF            PIC X(16).
           05  EXCC-BROKER-REF            PIC X(14).
           05  EXCC-FILLER          PIC X(29).
