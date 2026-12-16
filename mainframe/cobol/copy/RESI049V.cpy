      * ==================================================================
      * COPYBOOK : RESI049V - BALTIC INLAND RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESI049V.
           05  RESI-REC-TYPE        PIC X(2).
           05  RESI-RESERVE-NO            PIC X(12).
           05  RESI-INLAND-REF            PIC X(16).
           05  RESI-CREATED-BY            PIC X(12).
           05  RESI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RESI-CANCELLED-FLAG        PIC X.
           05  RESI-PRIORITY              PIC S9(9) COMP.
           05  RESI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RESI-EFFECTIVE-DATE        PIC 9(8).
           05  RESI-EFFECTIVE-DATE-R REDEFINES RESI-EFFECTIVE-DATE.
               10  RESI-YYYY  PIC 9(4).
               10  RESI-MM    PIC 99.
               10  RESI-DD    PIC 99.
           05  RESI-LINE-COUNT            PIC S9(9) COMP.
           05  RESI-FILLER          PIC X(35).
