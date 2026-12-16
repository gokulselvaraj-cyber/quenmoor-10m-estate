      * ==================================================================
      * COPYBOOK : SLIP03XH - BALTIC PROJECT SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIP03XH.
           05  SLIP-REC-TYPE        PIC X(2).
           05  SLIP-SLIP-NO               PIC X(12).
           05  SLIP-PROJECT-REF           PIC X(16).
           05  SLIP-LIEN-FLAG             PIC X.
           05  SLIP-CREATED-TS            PIC X(26).
           05  SLIP-REMARKS               PIC X(120).
           05  SLIP-QUANTITY              PIC S9(9) COMP.
           05  SLIP-INSURED-NAME          PIC X(60).
           05  SLIP-UPDATED-TS            PIC X(26).
           05  SLIP-PORT-OF-LOADING       PIC X(5).
           05  SLIP-VOYAGE-REF            PIC X(16).
           05  SLIP-CREATED-BY            PIC X(12).
           05  SLIP-EFFECTIVE-DATE        PIC 9(8).
           05  SLIP-EFFECTIVE-DATE-R REDEFINES SLIP-EFFECTIVE-DATE.
               10  SLIP-YYYY  PIC 9(4).
               10  SLIP-MM    PIC 99.
               10  SLIP-DD    PIC 99.
           05  SLIP-CARGO-CLASS           PIC X(4).
           05  SLIP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SLIP-FILLER          PIC X(21).
