      * ==================================================================
      * COPYBOOK : CARP073W - NORDIC1PROJECT CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARP073W.
           05  CARP-REC-TYPE        PIC X(2).
           05  CARP-CARRIER-NO            PIC X(12).
           05  CARP-PROJECT-REF           PIC X(12).
           05  CARP-CURRENCY-CODE         PIC X(3).
           05  CARP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARP-REMARKS               PIC X(120).
           05  CARP-LIEN-FLAG             PIC X.
           05  CARP-QUANTITY              PIC S9(9) COMP.
           05  CARP-PRIORITY              PIC S9(9) COMP.
           05  CARP-UPDATED-TS            PIC X(26).
           05  CARP-FILLER          PIC X(36).
