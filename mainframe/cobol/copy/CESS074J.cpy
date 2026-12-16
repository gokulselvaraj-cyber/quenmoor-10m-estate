      * ==================================================================
      * COPYBOOK : CESS074J - NORDIC1STORAGE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESS074J.
           05  CESS-REC-TYPE        PIC X(2).
           05  CESS-CESSION-NO            PIC X(12).
           05  CESS-STORAGE-REF           PIC X(10).
           05  CESS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CESS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CESS-QUANTITY              PIC S9(9) COMP.
           05  CESS-PORT-OF-DISCHARGE     PIC X(5).
           05  CESS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESS-PORT-OF-LOADING       PIC X(5).
           05  CESS-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CESS-TREATY-REF            PIC X(12).
           05  CESS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CESS-FILLER          PIC X(35).
