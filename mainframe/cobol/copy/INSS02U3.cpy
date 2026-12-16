      * ==================================================================
      * COPYBOOK : INSS02U3 - IBERIA STORAGE INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSS02U3.
           05  INSS-REC-TYPE        PIC X(2).
           05  INSS-INSURED-NO            PIC X(12).
           05  INSS-STORAGE-REF           PIC X(12).
           05  INSS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSS-CURRENCY-CODE         PIC X(3).
           05  INSS-TREATY-REF            PIC X(12).
           05  INSS-CREATED-TS            PIC X(26).
           05  INSS-LIEN-FLAG             PIC X.
           05  INSS-CREATED-BY            PIC X(12).
           05  INSS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSS-PORT-OF-DISCHARGE     PIC X(5).
           05  INSS-QUANTITY              PIC S9(9) COMP.
           05  INSS-FILLER          PIC X(19).
