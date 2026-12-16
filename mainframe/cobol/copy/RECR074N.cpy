      * ==================================================================
      * COPYBOOK : RECR074N - NORDIC1REINSURANCE RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECR074N.
           05  RECR-REC-TYPE        PIC X(2).
           05  RECR-RECONCILIATION-NO     PIC X(12).
           05  RECR-REINSURANCE-REF       PIC X(10).
           05  RECR-TREATY-REF            PIC X(12).
           05  RECR-COUNTRY-CODE          PIC X(2).
           05  RECR-LINE-COUNT            PIC S9(9) COMP.
           05  RECR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECR-LIEN-FLAG             PIC X.
           05  RECR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECR-CREATED-TS            PIC X(26).
           05  RECR-APPROVED-FLAG         PIC X.
           05  RECR-PORT-OF-DISCHARGE     PIC X(5).
           05  RECR-CONTACT-EMAIL         PIC X(80).
           05  RECR-CANCELLED-FLAG        PIC X.
           05  RECR-FILLER          PIC X(39).
