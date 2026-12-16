      * ==================================================================
      * COPYBOOK : LINF04O6 - LEVANT FLEET LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINF04O6.
           05  LINF-REC-TYPE        PIC X(2).
           05  LINF-LINESLIP-NO           PIC X(12).
           05  LINF-FLEET-REF             PIC X(12).
           05  LINF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LINF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINF-VOYAGE-REF            PIC X(16).
           05  LINF-LINE-COUNT            PIC S9(9) COMP.
           05  LINF-CREATED-BY            PIC X(12).
           05  LINF-CANCELLED-FLAG        PIC X.
           05  LINF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINF-FILLER          PIC X(22).
