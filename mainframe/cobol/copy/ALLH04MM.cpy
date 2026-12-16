      * ==================================================================
      * COPYBOOK : ALLH04MM - LEVANT HULL ALLOCATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ALLH04MM.
           05  ALLH-REC-TYPE        PIC X(2).
           05  ALLH-ALLOCATION-NO         PIC X(12).
           05  ALLH-HULL-REF              PIC X(16).
           05  ALLH-CREATED-TS            PIC X(26).
           05  ALLH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ALLH-LINE-COUNT            PIC S9(9) COMP.
           05  ALLH-LIEN-FLAG             PIC X.
           05  ALLH-VESSEL-NAME           PIC X(40).
           05  ALLH-CREATED-BY            PIC X(12).
           05  ALLH-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ALLH-FILLER          PIC X(38).
