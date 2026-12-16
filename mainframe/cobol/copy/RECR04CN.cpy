      * ==================================================================
      * COPYBOOK : RECR04CN - BALTIC REINSURANCE RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECR04CN.
           05  RECR-REC-TYPE        PIC X(2).
           05  RECR-RECONCILIATION-NO     PIC X(12).
           05  RECR-REINSURANCE-REF       PIC X(12).
           05  RECR-TREATY-REF            PIC X(12).
           05  RECR-SETTLEMENT-DATE       PIC 9(8).
           05  RECR-SETTLEMENT-DATE-R REDEFINES RECR-SETTLEMENT-DATE.
               10  RECR-YYYY  PIC 9(4).
               10  RECR-MM    PIC 99.
               10  RECR-DD    PIC 99.
           05  RECR-APPROVED-FLAG         PIC X.
           05  RECR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECR-PERIL-CODE            PIC X(4).
           05  RECR-CONTACT-EMAIL         PIC X(80).
           05  RECR-CREATED-BY            PIC X(12).
           05  RECR-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECR-PRIORITY              PIC S9(9) COMP.
           05  RECR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECR-SURVEYOR-REF          PIC X(12).
           05  RECR-FILLER          PIC X(39).
