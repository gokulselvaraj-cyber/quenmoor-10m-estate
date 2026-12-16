      * ==================================================================
      * COPYBOOK : EXCP01W1 - AMER PROJECT EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCP01W1.
           05  EXCP-REC-TYPE        PIC X(2).
           05  EXCP-EXCLUSION-NO          PIC X(12).
           05  EXCP-PROJECT-REF           PIC X(12).
           05  EXCP-SETTLEMENT-DATE       PIC 9(8).
           05  EXCP-SETTLEMENT-DATE-R REDEFINES EXCP-SETTLEMENT-DATE.
               10  EXCP-YYYY  PIC 9(4).
               10  EXCP-MM    PIC 99.
               10  EXCP-DD    PIC 99.
           05  EXCP-VESSEL-NAME           PIC X(40).
           05  EXCP-REMARKS               PIC X(120).
           05  EXCP-VOYAGE-REF            PIC X(16).
           05  EXCP-SURVEYOR-REF          PIC X(12).
           05  EXCP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCP-CURRENCY-CODE         PIC X(3).
           05  EXCP-LIEN-FLAG             PIC X.
           05  EXCP-CREATED-BY            PIC X(12).
           05  EXCP-FILLER          PIC X(17).
