      * ==================================================================
      * COPYBOOK : CONM054O - EMEA1MARINE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONM054O.
           05  CONM-REC-TYPE        PIC X(2).
           05  CONM-CONDITION-NO          PIC X(12).
           05  CONM-MARINE-REF            PIC X(12).
           05  CONM-APPROVED-FLAG         PIC X.
           05  CONM-PORT-OF-DISCHARGE     PIC X(5).
           05  CONM-VESSEL-NAME           PIC X(40).
           05  CONM-QUANTITY              PIC S9(9) COMP.
           05  CONM-BROKER-REF            PIC X(14).
           05  CONM-LINE-COUNT            PIC S9(9) COMP.
           05  CONM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CONM-LIEN-FLAG             PIC X.
           05  CONM-COUNTRY-CODE          PIC X(2).
           05  CONM-FILLER          PIC X(16).
