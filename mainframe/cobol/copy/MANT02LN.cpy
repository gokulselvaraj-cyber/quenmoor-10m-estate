      * ==================================================================
      * COPYBOOK : MANT02LN - NORDIC TRANSIT MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANT02LN.
           05  MANT-REC-TYPE        PIC X(2).
           05  MANT-MANIFEST-NO           PIC X(12).
           05  MANT-TRANSIT-REF           PIC X(10).
           05  MANT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANT-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  MANT-CANCELLED-FLAG        PIC X.
           05  MANT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANT-PERIL-CODE            PIC X(4).
           05  MANT-APPROVED-FLAG         PIC X.
           05  MANT-LIEN-FLAG             PIC X.
           05  MANT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  MANT-PORT-OF-DISCHARGE     PIC X(5).
           05  MANT-PRIORITY              PIC S9(9) COMP.
           05  MANT-VOYAGE-REF            PIC X(16).
           05  MANT-FILLER          PIC X(27).
