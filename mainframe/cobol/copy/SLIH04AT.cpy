      * ==================================================================
      * COPYBOOK : SLIH04AT - BALTIC HULL SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIH04AT.
           05  SLIH-REC-TYPE        PIC X(2).
           05  SLIH-SLIP-NO               PIC X(12).
           05  SLIH-HULL-REF              PIC X(16).
           05  SLIH-STATUS-CODE           PIC X(3).
           05  SLIH-PERIL-CODE            PIC X(4).
           05  SLIH-VOYAGE-REF            PIC X(16).
           05  SLIH-VESSEL-NAME           PIC X(40).
           05  SLIH-LIEN-FLAG             PIC X.
           05  SLIH-EFFECTIVE-DATE        PIC 9(8).
           05  SLIH-EFFECTIVE-DATE-R REDEFINES SLIH-EFFECTIVE-DATE.
               10  SLIH-YYYY  PIC 9(4).
               10  SLIH-MM    PIC 99.
               10  SLIH-DD    PIC 99.
           05  SLIH-CREATED-BY            PIC X(12).
           05  SLIH-APPROVED-FLAG         PIC X.
           05  SLIH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  SLIH-FILLER          PIC X(21).
