      * ==================================================================
      * COPYBOOK : DOCC028O - NORDIC CARGO DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCC028O.
           05  DOCC-REC-TYPE        PIC X(2).
           05  DOCC-DOCUMENT-NO           PIC X(12).
           05  DOCC-CARGO-REF             PIC X(10).
           05  DOCC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCC-CREATED-TS            PIC X(26).
           05  DOCC-VOYAGE-REF            PIC X(16).
           05  DOCC-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DOCC-CANCELLED-FLAG        PIC X.
           05  DOCC-APPROVED-FLAG         PIC X.
           05  DOCC-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DOCC-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DOCC-LINE-COUNT            PIC S9(9) COMP.
           05  DOCC-COUNTRY-CODE          PIC X(2).
           05  DOCC-VESSEL-NAME           PIC X(40).
           05  DOCC-FILLER          PIC X(16).
