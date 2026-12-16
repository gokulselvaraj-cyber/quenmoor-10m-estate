      * ==================================================================
      * COPYBOOK : RECL049B - BALTIC LIABILITY RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECL049B.
           05  RECL-REC-TYPE        PIC X(2).
           05  RECL-RECONCILIATION-NO     PIC X(12).
           05  RECL-LIABILITY-REF         PIC X(10).
           05  RECL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECL-VOYAGE-REF            PIC X(16).
           05  RECL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECL-LIEN-FLAG             PIC X.
           05  RECL-CREATED-BY            PIC X(12).
           05  RECL-SETTLEMENT-DATE       PIC 9(8).
           05  RECL-SETTLEMENT-DATE-R REDEFINES RECL-SETTLEMENT-DATE.
               10  RECL-YYYY  PIC 9(4).
               10  RECL-MM    PIC 99.
               10  RECL-DD    PIC 99.
           05  RECL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECL-QUANTITY              PIC S9(9) COMP.
           05  RECL-PORT-OF-LOADING       PIC X(5).
           05  RECL-REMARKS               PIC X(120).
           05  RECL-FILLER          PIC X(39).
