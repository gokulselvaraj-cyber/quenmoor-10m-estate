      * ==================================================================
      * COPYBOOK : ROUO00JC - OFFSHORE ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUO00JC.
           05  ROUO-REC-TYPE        PIC X(2).
           05  ROUO-ROUTE-NO              PIC X(12).
           05  ROUO-OFFSHORE-REF          PIC X(10).
           05  ROUO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ROUO-LIEN-FLAG             PIC X.
           05  ROUO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ROUO-CURRENCY-CODE         PIC X(3).
           05  ROUO-STATUS-CODE           PIC X(3).
           05  ROUO-LINE-COUNT            PIC S9(9) COMP.
           05  ROUO-QUANTITY              PIC S9(9) COMP.
           05  ROUO-FILLER          PIC X(16).
