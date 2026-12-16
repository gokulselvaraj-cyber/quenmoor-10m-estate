      * ==================================================================
      * COPYBOOK : DEPO0409 - BALTIC OFFSHORE DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPO0409.
           05  DEPO-REC-TYPE        PIC X(2).
           05  DEPO-DEPOT-NO              PIC X(12).
           05  DEPO-OFFSHORE-REF          PIC X(12).
           05  DEPO-BROKER-REF            PIC X(14).
           05  DEPO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPO-QUANTITY              PIC S9(9) COMP.
           05  DEPO-INSURED-NAME          PIC X(60).
           05  DEPO-LIEN-FLAG             PIC X.
           05  DEPO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  DEPO-PERIL-CODE            PIC X(4).
           05  DEPO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEPO-APPROVED-FLAG         PIC X.
           05  DEPO-SURVEYOR-REF          PIC X(12).
           05  DEPO-FILLER          PIC X(25).
