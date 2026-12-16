      * ==================================================================
      * COPYBOOK : BORF015X - APAC FLEET BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORF015X.
           05  BORF-REC-TYPE        PIC X(2).
           05  BORF-BORDEREAU-NO          PIC X(12).
           05  BORF-FLEET-REF             PIC X(12).
           05  BORF-CANCELLED-FLAG        PIC X.
           05  BORF-CURRENCY-CODE         PIC X(3).
           05  BORF-APPROVED-FLAG         PIC X.
           05  BORF-VESSEL-NAME           PIC X(40).
           05  BORF-SURVEYOR-REF          PIC X(12).
           05  BORF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORF-REMARKS               PIC X(120).
           05  BORF-COUNTRY-CODE          PIC X(2).
           05  BORF-VOYAGE-REF            PIC X(16).
           05  BORF-LINE-COUNT            PIC S9(9) COMP.
           05  BORF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BORF-FILLER          PIC X(37).
