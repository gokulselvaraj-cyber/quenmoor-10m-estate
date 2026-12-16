      * ==================================================================
      * COPYBOOK : PORL02Z2 - IBERIA LIABILITY PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORL02Z2.
           05  PORL-REC-TYPE        PIC X(2).
           05  PORL-PORT-NO               PIC X(12).
           05  PORL-LIABILITY-REF         PIC X(10).
           05  PORL-APPROVED-FLAG         PIC X.
           05  PORL-PERIL-CODE            PIC X(4).
           05  PORL-SURVEYOR-REF          PIC X(12).
           05  PORL-LINE-COUNT            PIC S9(9) COMP.
           05  PORL-VESSEL-NAME           PIC X(40).
           05  PORL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PORL-VOYAGE-REF            PIC X(16).
           05  PORL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PORL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PORL-FILLER          PIC X(30).
