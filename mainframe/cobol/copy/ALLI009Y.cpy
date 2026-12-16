      * ==================================================================
      * COPYBOOK : ALLI009Y - INLAND ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLI009Y.
           05  ALLI-REC-TYPE        PIC X(2).
           05  ALLI-ALLOCATION-NO         PIC X(12).
           05  ALLI-INLAND-REF            PIC X(12).
           05  ALLI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ALLI-LIEN-FLAG             PIC X.
           05  ALLI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ALLI-CANCELLED-FLAG        PIC X.
           05  ALLI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ALLI-APPROVED-FLAG         PIC X.
           05  ALLI-EFFECTIVE-DATE        PIC 9(8).
           05  ALLI-EFFECTIVE-DATE-R REDEFINES ALLI-EFFECTIVE-DATE.
               10  ALLI-YYYY  PIC 9(4).
               10  ALLI-MM    PIC 99.
               10  ALLI-DD    PIC 99.
           05  ALLI-PORT-OF-LOADING       PIC X(5).
           05  ALLI-FILLER          PIC X(38).
