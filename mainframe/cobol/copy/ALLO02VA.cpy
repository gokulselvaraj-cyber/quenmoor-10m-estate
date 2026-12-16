      * ==================================================================
      * COPYBOOK : ALLO02VA - IBERIA OFFSHORE ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLO02VA.
           05  ALLO-REC-TYPE        PIC X(2).
           05  ALLO-ALLOCATION-NO         PIC X(12).
           05  ALLO-OFFSHORE-REF          PIC X(16).
           05  ALLO-CANCELLED-FLAG        PIC X.
           05  ALLO-LIEN-FLAG             PIC X.
           05  ALLO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ALLO-VESSEL-NAME           PIC X(40).
           05  ALLO-CREATED-BY            PIC X(12).
           05  ALLO-LINE-COUNT            PIC S9(9) COMP.
           05  ALLO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLO-TREATY-REF            PIC X(12).
           05  ALLO-FILLER          PIC X(38).
