      * ==================================================================
      * COPYBOOK : EXCO04Y1 - LEVANT OFFSHORE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCO04Y1.
           05  EXCO-REC-TYPE        PIC X(2).
           05  EXCO-EXCLUSION-NO          PIC X(12).
           05  EXCO-OFFSHORE-REF          PIC X(10).
           05  EXCO-APPROVED-FLAG         PIC X.
           05  EXCO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCO-EFFECTIVE-DATE        PIC 9(8).
           05  EXCO-EFFECTIVE-DATE-R REDEFINES EXCO-EFFECTIVE-DATE.
               10  EXCO-YYYY  PIC 9(4).
               10  EXCO-MM    PIC 99.
               10  EXCO-DD    PIC 99.
           05  EXCO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCO-CREATED-TS            PIC X(26).
           05  EXCO-CURRENCY-CODE         PIC X(3).
           05  EXCO-VOYAGE-REF            PIC X(16).
           05  EXCO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCO-PERIL-CODE            PIC X(4).
           05  EXCO-SURVEYOR-REF          PIC X(12).
           05  EXCO-LIEN-FLAG             PIC X.
           05  EXCO-VESSEL-NAME           PIC X(40).
           05  EXCO-FILLER          PIC X(17).
