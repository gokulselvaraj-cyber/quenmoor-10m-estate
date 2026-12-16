      * ==================================================================
      * COPYBOOK : CESS04WJ - LEVANT STORAGE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESS04WJ.
           05  CESS-REC-TYPE        PIC X(2).
           05  CESS-CESSION-NO            PIC X(12).
           05  CESS-STORAGE-REF           PIC X(12).
           05  CESS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CESS-PERIL-CODE            PIC X(4).
           05  CESS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CESS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CESS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CESS-REMARKS               PIC X(120).
           05  CESS-SURVEYOR-REF          PIC X(12).
           05  CESS-CANCELLED-FLAG        PIC X.
           05  CESS-CURRENCY-CODE         PIC X(3).
           05  CESS-PORT-OF-DISCHARGE     PIC X(5).
           05  CESS-FILLER          PIC X(35).
