      * ==================================================================
      * COPYBOOK : INSI03WF - BALTIC INLAND INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSI03WF.
           05  INSI-REC-TYPE        PIC X(2).
           05  INSI-INSURED-NO            PIC X(12).
           05  INSI-INLAND-REF            PIC X(12).
           05  INSI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSI-VOYAGE-REF            PIC X(16).
           05  INSI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSI-APPROVED-FLAG         PIC X.
           05  INSI-CREATED-TS            PIC X(26).
           05  INSI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSI-REMARKS               PIC X(120).
           05  INSI-FILLER          PIC X(31).
