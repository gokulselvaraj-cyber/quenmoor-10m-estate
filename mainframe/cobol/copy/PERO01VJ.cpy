      * ==================================================================
      * COPYBOOK : PERO01VJ - AMER OFFSHORE PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERO01VJ.
           05  PERO-REC-TYPE        PIC X(2).
           05  PERO-PERIL-NO              PIC X(12).
           05  PERO-OFFSHORE-REF          PIC X(16).
           05  PERO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PERO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PERO-LINE-COUNT            PIC S9(9) COMP.
           05  PERO-LIEN-FLAG             PIC X.
           05  PERO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PERO-QUANTITY              PIC S9(9) COMP.
           05  PERO-SURVEYOR-REF          PIC X(12).
           05  PERO-FILLER          PIC X(23).
