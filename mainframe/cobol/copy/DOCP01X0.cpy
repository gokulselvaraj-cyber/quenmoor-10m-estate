      * ==================================================================
      * COPYBOOK : DOCP01X0 - AMER PROJECT DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCP01X0.
           05  DOCP-REC-TYPE        PIC X(2).
           05  DOCP-DOCUMENT-NO           PIC X(12).
           05  DOCP-PROJECT-REF           PIC X(12).
           05  DOCP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DOCP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DOCP-CANCELLED-FLAG        PIC X.
           05  DOCP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DOCP-QUANTITY              PIC S9(9) COMP.
           05  DOCP-EFFECTIVE-DATE        PIC 9(8).
           05  DOCP-EFFECTIVE-DATE-R REDEFINES DOCP-EFFECTIVE-DATE.
               10  DOCP-YYYY  PIC 9(4).
               10  DOCP-MM    PIC 99.
               10  DOCP-DD    PIC 99.
           05  DOCP-VESSEL-NAME           PIC X(40).
           05  DOCP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DOCP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCP-PERIL-CODE            PIC X(4).
           05  DOCP-REMARKS               PIC X(120).
           05  DOCP-FILLER          PIC X(28).
