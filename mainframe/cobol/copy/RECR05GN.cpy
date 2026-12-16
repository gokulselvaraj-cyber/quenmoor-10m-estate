      * ==================================================================
      * COPYBOOK : RECR05GN - EMEA1REINSURANCE RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECR05GN.
           05  RECR-REC-TYPE        PIC X(2).
           05  RECR-RECONCILIATION-NO     PIC X(12).
           05  RECR-REINSURANCE-REF       PIC X(16).
           05  RECR-CARGO-CLASS           PIC X(4).
           05  RECR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECR-LINE-COUNT            PIC S9(9) COMP.
           05  RECR-VOYAGE-REF            PIC X(16).
           05  RECR-PERIL-CODE            PIC X(4).
           05  RECR-QUANTITY              PIC S9(9) COMP.
           05  RECR-COUNTRY-CODE          PIC X(2).
           05  RECR-CREATED-BY            PIC X(12).
           05  RECR-UPDATED-TS            PIC X(26).
           05  RECR-APPROVED-FLAG         PIC X.
           05  RECR-CANCELLED-FLAG        PIC X.
           05  RECR-LIEN-FLAG             PIC X.
           05  RECR-FILLER          PIC X(39).
