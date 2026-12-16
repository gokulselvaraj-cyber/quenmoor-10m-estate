      * ==================================================================
      * COPYBOOK : HOLM03HZ - GULF MARINE HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLM03HZ.
           05  HOLM-REC-TYPE        PIC X(2).
           05  HOLM-HOLD-NO               PIC X(12).
           05  HOLM-MARINE-REF            PIC X(12).
           05  HOLM-CREATED-BY            PIC X(12).
           05  HOLM-QUANTITY              PIC S9(9) COMP.
           05  HOLM-CONTACT-EMAIL         PIC X(80).
           05  HOLM-VOYAGE-REF            PIC X(16).
           05  HOLM-CURRENCY-CODE         PIC X(3).
           05  HOLM-REMARKS               PIC X(120).
           05  HOLM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  HOLM-FILLER          PIC X(39).
