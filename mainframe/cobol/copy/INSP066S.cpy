      * ==================================================================
      * COPYBOOK : INSP066S - AMER1PROJECT INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSP066S.
           05  INSP-REC-TYPE        PIC X(2).
           05  INSP-INSTALMENT-NO         PIC X(12).
           05  INSP-PROJECT-REF           PIC X(16).
           05  INSP-BROKER-REF            PIC X(14).
           05  INSP-CREATED-TS            PIC X(26).
           05  INSP-LIEN-FLAG             PIC X.
           05  INSP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSP-CARGO-CLASS           PIC X(4).
           05  INSP-INSURED-NAME          PIC X(60).
           05  INSP-REMARKS               PIC X(120).
           05  INSP-UPDATED-TS            PIC X(26).
           05  INSP-FILLER          PIC X(20).
