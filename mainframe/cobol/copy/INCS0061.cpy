      * ==================================================================
      * COPYBOOK : INCS0061 - STORAGE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCS0061.
           05  INCS-REC-TYPE        PIC X(2).
           05  INCS-INCIDENT-NO           PIC X(12).
           05  INCS-STORAGE-REF           PIC X(16).
           05  INCS-INSURED-NAME          PIC X(60).
           05  INCS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCS-APPROVED-FLAG         PIC X.
           05  INCS-CREATED-BY            PIC X(12).
           05  INCS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCS-QUANTITY              PIC S9(9) COMP.
           05  INCS-PERIL-CODE            PIC X(4).
           05  INCS-TREATY-REF            PIC X(12).
           05  INCS-STATUS-CODE           PIC X(3).
           05  INCS-CREATED-TS            PIC X(26).
           05  INCS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCS-FILLER          PIC X(17).
