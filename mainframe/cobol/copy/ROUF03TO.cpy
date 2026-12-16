      * ==================================================================
      * COPYBOOK : ROUF03TO - GULF FLEET ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUF03TO.
           05  ROUF-REC-TYPE        PIC X(2).
           05  ROUF-ROUTE-NO              PIC X(12).
           05  ROUF-FLEET-REF             PIC X(16).
           05  ROUF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ROUF-CANCELLED-FLAG        PIC X.
           05  ROUF-CURRENCY-CODE         PIC X(3).
           05  ROUF-APPROVED-FLAG         PIC X.
           05  ROUF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ROUF-TREATY-REF            PIC X(12).
           05  ROUF-LIEN-FLAG             PIC X.
           05  ROUF-PRIORITY              PIC S9(9) COMP.
           05  ROUF-STATUS-CODE           PIC X(3).
           05  ROUF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ROUF-LINE-COUNT            PIC S9(9) COMP.
           05  ROUF-FILLER          PIC X(28).
