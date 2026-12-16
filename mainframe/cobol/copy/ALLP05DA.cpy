      * ==================================================================
      * COPYBOOK : ALLP05DA - EMEA1PROJECT ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLP05DA.
           05  ALLP-REC-TYPE        PIC X(2).
           05  ALLP-ALLOCATION-NO         PIC X(12).
           05  ALLP-PROJECT-REF           PIC X(16).
           05  ALLP-CURRENCY-CODE         PIC X(3).
           05  ALLP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLP-LIEN-FLAG             PIC X.
           05  ALLP-CANCELLED-FLAG        PIC X.
           05  ALLP-PRIORITY              PIC S9(9) COMP.
           05  ALLP-TREATY-REF            PIC X(12).
           05  ALLP-VESSEL-NAME           PIC X(40).
           05  ALLP-PORT-OF-DISCHARGE     PIC X(5).
           05  ALLP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ALLP-FILLER          PIC X(38).
