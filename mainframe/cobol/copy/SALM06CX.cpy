      * ==================================================================
      * COPYBOOK : SALM06CX - AMER1MARINE SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALM06CX.
           05  SALM-REC-TYPE        PIC X(2).
           05  SALM-SALVAGE-NO            PIC X(12).
           05  SALM-MARINE-REF            PIC X(12).
           05  SALM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SALM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SALM-COUNTRY-CODE          PIC X(2).
           05  SALM-LINE-COUNT            PIC S9(9) COMP.
           05  SALM-LIEN-FLAG             PIC X.
           05  SALM-CONTACT-EMAIL         PIC X(80).
           05  SALM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SALM-FILLER          PIC X(25).
