      * ==================================================================
      * COPYBOOK : VESI067P - AMER1INLAND VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESI067P.
           05  VESI-REC-TYPE        PIC X(2).
           05  VESI-VESSEL-NO             PIC X(12).
           05  VESI-INLAND-REF            PIC X(12).
           05  VESI-CREATED-TS            PIC X(26).
           05  VESI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  VESI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VESI-INSURED-NAME          PIC X(60).
           05  VESI-REMARKS               PIC X(120).
           05  VESI-APPROVED-FLAG         PIC X.
           05  VESI-LINE-COUNT            PIC S9(9) COMP.
           05  VESI-FILLER          PIC X(29).
