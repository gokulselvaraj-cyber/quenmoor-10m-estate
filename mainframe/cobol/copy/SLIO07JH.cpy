      * ==================================================================
      * COPYBOOK : SLIO07JH - IBERIA1OFFSHORE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIO07JH.
           05  SLIO-REC-TYPE        PIC X(2).
           05  SLIO-SLIP-NO               PIC X(12).
           05  SLIO-OFFSHORE-REF          PIC X(16).
           05  SLIO-STATUS-CODE           PIC X(3).
           05  SLIO-PORT-OF-LOADING       PIC X(5).
           05  SLIO-UPDATED-TS            PIC X(26).
           05  SLIO-PERIL-CODE            PIC X(4).
           05  SLIO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SLIO-LIEN-FLAG             PIC X.
           05  SLIO-TREATY-REF            PIC X(12).
           05  SLIO-CURRENCY-CODE         PIC X(3).
           05  SLIO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SLIO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIO-APPROVED-FLAG         PIC X.
           05  SLIO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SLIO-FILLER          PIC X(21).
