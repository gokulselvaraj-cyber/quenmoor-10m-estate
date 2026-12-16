      * ==================================================================
      * COPYBOOK : BORM01WL - AMER MARINE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORM01WL.
           05  BORM-REC-TYPE        PIC X(2).
           05  BORM-BORDEREAU-NO          PIC X(12).
           05  BORM-MARINE-REF            PIC X(10).
           05  BORM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORM-QUANTITY              PIC S9(9) COMP.
           05  BORM-EFFECTIVE-DATE        PIC 9(8).
           05  BORM-EFFECTIVE-DATE-R REDEFINES BORM-EFFECTIVE-DATE.
               10  BORM-YYYY  PIC 9(4).
               10  BORM-MM    PIC 99.
               10  BORM-DD    PIC 99.
           05  BORM-PRIORITY              PIC S9(9) COMP.
           05  BORM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BORM-STATUS-CODE           PIC X(3).
           05  BORM-CREATED-BY            PIC X(12).
           05  BORM-REMARKS               PIC X(120).
           05  BORM-LIEN-FLAG             PIC X.
           05  BORM-FILLER          PIC X(37).
