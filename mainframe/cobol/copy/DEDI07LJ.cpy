      * ==================================================================
      * COPYBOOK : DEDI07LJ - IBERIA1INLAND DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDI07LJ.
           05  DEDI-REC-TYPE        PIC X(2).
           05  DEDI-DEDUCTIBLE-NO         PIC X(12).
           05  DEDI-INLAND-REF            PIC X(10).
           05  DEDI-SETTLEMENT-DATE       PIC 9(8).
           05  DEDI-SETTLEMENT-DATE-R REDEFINES DEDI-SETTLEMENT-DATE.
               10  DEDI-YYYY  PIC 9(4).
               10  DEDI-MM    PIC 99.
               10  DEDI-DD    PIC 99.
           05  DEDI-REMARKS               PIC X(120).
           05  DEDI-CREATED-TS            PIC X(26).
           05  DEDI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEDI-VESSEL-NAME           PIC X(40).
           05  DEDI-UPDATED-TS            PIC X(26).
           05  DEDI-LIEN-FLAG             PIC X.
           05  DEDI-FILLER          PIC X(23).
