      * ==================================================================
      * COPYBOOK : DOCP03L0 - GULF PROJECT DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCP03L0.
           05  DOCP-REC-TYPE        PIC X(2).
           05  DOCP-DOCUMENT-NO           PIC X(12).
           05  DOCP-PROJECT-REF           PIC X(16).
           05  DOCP-LIEN-FLAG             PIC X.
           05  DOCP-SURVEYOR-REF          PIC X(12).
           05  DOCP-INSURED-NAME          PIC X(60).
           05  DOCP-UPDATED-TS            PIC X(26).
           05  DOCP-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCP-VOYAGE-REF            PIC X(16).
           05  DOCP-PERIL-CODE            PIC X(4).
           05  DOCP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DOCP-APPROVED-FLAG         PIC X.
           05  DOCP-QUANTITY              PIC S9(9) COMP.
           05  DOCP-SETTLEMENT-DATE       PIC 9(8).
           05  DOCP-SETTLEMENT-DATE-R REDEFINES DOCP-SETTLEMENT-DATE.
               10  DOCP-YYYY  PIC 9(4).
               10  DOCP-MM    PIC 99.
               10  DOCP-DD    PIC 99.
           05  DOCP-EFFECTIVE-DATE        PIC 9(8).
           05  DOCP-EFFECTIVE-DATE-R REDEFINES DOCP-EFFECTIVE-DATE.
               10  DOCP-YYYY  PIC 9(4).
               10  DOCP-MM    PIC 99.
               10  DOCP-DD    PIC 99.
           05  DOCP-FILLER          PIC X(28).
