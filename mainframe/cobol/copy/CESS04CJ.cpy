      * ==================================================================
      * COPYBOOK : CESS04CJ - BALTIC STORAGE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESS04CJ.
           05  CESS-REC-TYPE        PIC X(2).
           05  CESS-CESSION-NO            PIC X(12).
           05  CESS-STORAGE-REF           PIC X(12).
           05  CESS-BROKER-REF            PIC X(14).
           05  CESS-SETTLEMENT-DATE       PIC 9(8).
           05  CESS-SETTLEMENT-DATE-R REDEFINES CESS-SETTLEMENT-DATE.
               10  CESS-YYYY  PIC 9(4).
               10  CESS-MM    PIC 99.
               10  CESS-DD    PIC 99.
           05  CESS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESS-PERIL-CODE            PIC X(4).
           05  CESS-LIEN-FLAG             PIC X.
           05  CESS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CESS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CESS-FILLER          PIC X(35).
