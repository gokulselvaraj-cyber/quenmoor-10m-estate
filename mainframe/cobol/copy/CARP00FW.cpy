      * ==================================================================
      * COPYBOOK : CARP00FW - PROJECT CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARP00FW.
           05  CARP-REC-TYPE        PIC X(2).
           05  CARP-CARRIER-NO            PIC X(12).
           05  CARP-PROJECT-REF           PIC X(16).
           05  CARP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CARP-LIEN-FLAG             PIC X.
           05  CARP-VOYAGE-REF            PIC X(16).
           05  CARP-CURRENCY-CODE         PIC X(3).
           05  CARP-PRIORITY              PIC S9(9) COMP.
           05  CARP-INSURED-NAME          PIC X(60).
           05  CARP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CARP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CARP-FILLER          PIC X(36).
