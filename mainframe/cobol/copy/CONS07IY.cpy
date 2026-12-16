      * ==================================================================
      * COPYBOOK : CONS07IY - IBERIA1STORAGE CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONS07IY.
           05  CONS-REC-TYPE        PIC X(2).
           05  CONS-CONTAINER-NO          PIC X(12).
           05  CONS-STORAGE-REF           PIC X(16).
           05  CONS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONS-CURRENCY-CODE         PIC X(3).
           05  CONS-LIEN-FLAG             PIC X.
           05  CONS-PRIORITY              PIC S9(9) COMP.
           05  CONS-PORT-OF-DISCHARGE     PIC X(5).
           05  CONS-PORT-OF-LOADING       PIC X(5).
           05  CONS-PERIL-CODE            PIC X(4).
           05  CONS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONS-FILLER          PIC X(26).
