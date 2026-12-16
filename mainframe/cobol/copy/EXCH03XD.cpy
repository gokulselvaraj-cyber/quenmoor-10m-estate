      * ==================================================================
      * COPYBOOK : EXCH03XD - BALTIC HULL EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCH03XD.
           05  EXCH-REC-TYPE        PIC X(2).
           05  EXCH-EXCLUSION-NO          PIC X(12).
           05  EXCH-HULL-REF              PIC X(12).
           05  EXCH-SURVEYOR-REF          PIC X(12).
           05  EXCH-CREATED-BY            PIC X(12).
           05  EXCH-TREATY-REF            PIC X(12).
           05  EXCH-QUANTITY              PIC S9(9) COMP.
           05  EXCH-VOYAGE-REF            PIC X(16).
           05  EXCH-PERIL-CODE            PIC X(4).
           05  EXCH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCH-FILLER          PIC X(17).
