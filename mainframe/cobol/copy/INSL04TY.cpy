      * ==================================================================
      * COPYBOOK : INSL04TY - LEVANT LIABILITY INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSL04TY.
           05  INSL-REC-TYPE        PIC X(2).
           05  INSL-INSPECTION-NO         PIC X(12).
           05  INSL-LIABILITY-REF         PIC X(10).
           05  INSL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSL-CANCELLED-FLAG        PIC X.
           05  INSL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSL-BROKER-REF            PIC X(14).
           05  INSL-LINE-COUNT            PIC S9(9) COMP.
           05  INSL-CREATED-BY            PIC X(12).
           05  INSL-FILLER          PIC X(38).
