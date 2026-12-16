      * ==================================================================
      * COPYBOOK : SETR059F - EMEA1REINSURANCE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETR059F.
           05  SETR-REC-TYPE        PIC X(2).
           05  SETR-SETTLEMENT-NO         PIC X(12).
           05  SETR-REINSURANCE-REF       PIC X(12).
           05  SETR-LIEN-FLAG             PIC X.
           05  SETR-STATUS-CODE           PIC X(3).
           05  SETR-APPROVED-FLAG         PIC X.
           05  SETR-PERIL-CODE            PIC X(4).
           05  SETR-VESSEL-NAME           PIC X(40).
           05  SETR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SETR-UPDATED-TS            PIC X(26).
           05  SETR-CREATED-TS            PIC X(26).
           05  SETR-FILLER          PIC X(19).
