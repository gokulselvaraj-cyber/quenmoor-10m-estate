      * ==================================================================
      * COPYBOOK : ALLS07JM - IBERIA1STORAGE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLS07JM.
           05  ALLS-REC-TYPE        PIC X(2).
           05  ALLS-ALLOCATION-NO         PIC X(12).
           05  ALLS-STORAGE-REF           PIC X(12).
           05  ALLS-TREATY-REF            PIC X(12).
           05  ALLS-EFFECTIVE-DATE        PIC 9(8).
           05  ALLS-EFFECTIVE-DATE-R REDEFINES ALLS-EFFECTIVE-DATE.
               10  ALLS-YYYY  PIC 9(4).
               10  ALLS-MM    PIC 99.
               10  ALLS-DD    PIC 99.
           05  ALLS-PERIL-CODE            PIC X(4).
           05  ALLS-LIEN-FLAG             PIC X.
           05  ALLS-CREATED-TS            PIC X(26).
           05  ALLS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ALLS-CREATED-BY            PIC X(12).
           05  ALLS-CANCELLED-FLAG        PIC X.
           05  ALLS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLS-FILLER          PIC X(26).
