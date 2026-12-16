      * ==================================================================
      * COPYBOOK : RATL01S4 - AMER LIABILITY RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATL01S4.
           05  RATL-REC-TYPE        PIC X(2).
           05  RATL-RATE-NO               PIC X(12).
           05  RATL-LIABILITY-REF         PIC X(10).
           05  RATL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATL-VESSEL-NAME           PIC X(40).
           05  RATL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RATL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RATL-CREATED-BY            PIC X(12).
           05  RATL-PRIORITY              PIC S9(9) COMP.
           05  RATL-REMARKS               PIC X(120).
           05  RATL-PERIL-CODE            PIC X(4).
           05  RATL-FILLER          PIC X(20).
