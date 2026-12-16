      * ==================================================================
      * COPYBOOK : POLS042O - BALTIC STORAGE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLS042O.
           05  POLS-REC-TYPE        PIC X(2).
           05  POLS-POLICY-NO             PIC X(12).
           05  POLS-STORAGE-REF           PIC X(12).
           05  POLS-REMARKS               PIC X(120).
           05  POLS-SETTLEMENT-DATE       PIC 9(8).
           05  POLS-SETTLEMENT-DATE-R REDEFINES POLS-SETTLEMENT-DATE.
               10  POLS-YYYY  PIC 9(4).
               10  POLS-MM    PIC 99.
               10  POLS-DD    PIC 99.
           05  POLS-LIEN-FLAG             PIC X.
           05  POLS-QUANTITY              PIC S9(9) COMP.
           05  POLS-STATUS-CODE           PIC X(3).
           05  POLS-CANCELLED-FLAG        PIC X.
           05  POLS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  POLS-UPDATED-TS            PIC X(26).
           05  POLS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  POLS-EFFECTIVE-DATE        PIC 9(8).
           05  POLS-EFFECTIVE-DATE-R REDEFINES POLS-EFFECTIVE-DATE.
               10  POLS-YYYY  PIC 9(4).
               10  POLS-MM    PIC 99.
               10  POLS-DD    PIC 99.
           05  POLS-FILLER          PIC X(16).
