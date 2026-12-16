      * ==================================================================
      * COPYBOOK : RECH040Z - BALTIC HULL RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECH040Z.
           05  RECH-REC-TYPE        PIC X(2).
           05  RECH-RECONCILIATION-NO     PIC X(12).
           05  RECH-HULL-REF              PIC X(10).
           05  RECH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RECH-STATUS-CODE           PIC X(3).
           05  RECH-INSURED-NAME          PIC X(60).
           05  RECH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECH-LIEN-FLAG             PIC X.
           05  RECH-VOYAGE-REF            PIC X(16).
           05  RECH-COUNTRY-CODE          PIC X(2).
           05  RECH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECH-EFFECTIVE-DATE        PIC 9(8).
           05  RECH-EFFECTIVE-DATE-R REDEFINES RECH-EFFECTIVE-DATE.
               10  RECH-YYYY  PIC 9(4).
               10  RECH-MM    PIC 99.
               10  RECH-DD    PIC 99.
           05  RECH-PERIL-CODE            PIC X(4).
           05  RECH-FILLER          PIC X(27).
