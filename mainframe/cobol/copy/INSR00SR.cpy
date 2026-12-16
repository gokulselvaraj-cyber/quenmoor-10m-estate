      * ==================================================================
      * COPYBOOK : INSR00SR - EMEA REINSURANCE INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSR00SR.
           05  INSR-REC-TYPE        PIC X(2).
           05  INSR-INSURED-NO            PIC X(12).
           05  INSR-REINSURANCE-REF       PIC X(10).
           05  INSR-PERIL-CODE            PIC X(4).
           05  INSR-LIEN-FLAG             PIC X.
           05  INSR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSR-CREATED-TS            PIC X(26).
           05  INSR-LINE-COUNT            PIC S9(9) COMP.
           05  INSR-QUANTITY              PIC S9(9) COMP.
           05  INSR-CANCELLED-FLAG        PIC X.
           05  INSR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSR-FILLER          PIC X(19).
