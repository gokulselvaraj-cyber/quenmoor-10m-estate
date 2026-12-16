      * ==================================================================
      * COPYBOOK : POLO04EC - BALTIC OFFSHORE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLO04EC.
           05  POLO-REC-TYPE        PIC X(2).
           05  POLO-POLICY-NO             PIC X(12).
           05  POLO-OFFSHORE-REF          PIC X(12).
           05  POLO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  POLO-LIEN-FLAG             PIC X.
           05  POLO-BROKER-REF            PIC X(14).
           05  POLO-STATUS-CODE           PIC X(3).
           05  POLO-CURRENCY-CODE         PIC X(3).
           05  POLO-PRIORITY              PIC S9(9) COMP.
           05  POLO-CREATED-BY            PIC X(12).
           05  POLO-LINE-COUNT            PIC S9(9) COMP.
           05  POLO-CANCELLED-FLAG        PIC X.
           05  POLO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  POLO-FILLER          PIC X(28).
