      * ==================================================================
      * COPYBOOK : COML03WI - BALTIC LIABILITY COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COML03WI.
           05  COML-REC-TYPE        PIC X(2).
           05  COML-COMMISSION-NO         PIC X(12).
           05  COML-LIABILITY-REF         PIC X(10).
           05  COML-CARGO-CLASS           PIC X(4).
           05  COML-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COML-CURRENCY-CODE         PIC X(3).
           05  COML-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COML-LIEN-FLAG             PIC X.
           05  COML-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  COML-COUNTRY-CODE          PIC X(2).
           05  COML-FILLER          PIC X(34).
