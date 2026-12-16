      * ==================================================================
      * COPYBOOK : QUOP01T2 - AMER PROJECT QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOP01T2.
           05  QUOP-REC-TYPE        PIC X(2).
           05  QUOP-QUOTE-NO              PIC X(12).
           05  QUOP-PROJECT-REF           PIC X(12).
           05  QUOP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOP-PORT-OF-LOADING       PIC X(5).
           05  QUOP-LIEN-FLAG             PIC X.
           05  QUOP-VESSEL-NAME           PIC X(40).
           05  QUOP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  QUOP-VOYAGE-REF            PIC X(16).
           05  QUOP-PERIL-CODE            PIC X(4).
           05  QUOP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  QUOP-LINE-COUNT            PIC S9(9) COMP.
           05  QUOP-FILLER          PIC X(30).
