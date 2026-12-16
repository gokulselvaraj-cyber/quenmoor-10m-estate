      * ==================================================================
      * COPYBOOK : ALLI081Y - GULF1INLAND ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLI081Y.
           05  ALLI-REC-TYPE        PIC X(2).
           05  ALLI-ALLOCATION-NO         PIC X(12).
           05  ALLI-INLAND-REF            PIC X(16).
           05  ALLI-COUNTRY-CODE          PIC X(2).
           05  ALLI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ALLI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLI-LIEN-FLAG             PIC X.
           05  ALLI-PORT-OF-LOADING       PIC X(5).
           05  ALLI-VOYAGE-REF            PIC X(16).
           05  ALLI-REMARKS               PIC X(120).
           05  ALLI-CURRENCY-CODE         PIC X(3).
           05  ALLI-CANCELLED-FLAG        PIC X.
           05  ALLI-PRIORITY              PIC S9(9) COMP.
           05  ALLI-CREATED-BY            PIC X(12).
           05  ALLI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ALLI-FILLER          PIC X(38).
