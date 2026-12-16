      * ==================================================================
      * COPYBOOK : ACCH04MA - LEVANT HULL ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCH04MA.
           05  ACCH-REC-TYPE        PIC X(2).
           05  ACCH-ACCUMULATION-NO       PIC X(12).
           05  ACCH-HULL-REF              PIC X(12).
           05  ACCH-LINE-COUNT            PIC S9(9) COMP.
           05  ACCH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ACCH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ACCH-CREATED-BY            PIC X(12).
           05  ACCH-COUNTRY-CODE          PIC X(2).
           05  ACCH-CREATED-TS            PIC X(26).
           05  ACCH-PORT-OF-DISCHARGE     PIC X(5).
           05  ACCH-FILLER          PIC X(26).
