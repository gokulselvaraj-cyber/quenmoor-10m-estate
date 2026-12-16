      * ==================================================================
      * COPYBOOK : ENDL03XT - BALTIC LIABILITY ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDL03XT.
           05  ENDL-REC-TYPE        PIC X(2).
           05  ENDL-ENDORSEMENT-NO        PIC X(12).
           05  ENDL-LIABILITY-REF         PIC X(12).
           05  ENDL-REMARKS               PIC X(120).
           05  ENDL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ENDL-PERIL-CODE            PIC X(4).
           05  ENDL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ENDL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ENDL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ENDL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ENDL-FILLER          PIC X(33).
