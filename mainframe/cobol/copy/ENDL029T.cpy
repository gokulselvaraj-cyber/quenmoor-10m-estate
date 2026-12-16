      * ==================================================================
      * COPYBOOK : ENDL029T - NORDIC LIABILITY ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDL029T.
           05  ENDL-REC-TYPE        PIC X(2).
           05  ENDL-ENDORSEMENT-NO        PIC X(12).
           05  ENDL-LIABILITY-REF         PIC X(10).
           05  ENDL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ENDL-VESSEL-NAME           PIC X(40).
           05  ENDL-CARGO-CLASS           PIC X(4).
           05  ENDL-COUNTRY-CODE          PIC X(2).
           05  ENDL-INSURED-NAME          PIC X(60).
           05  ENDL-QUANTITY              PIC S9(9) COMP.
           05  ENDL-CREATED-BY            PIC X(12).
           05  ENDL-STATUS-CODE           PIC X(3).
           05  ENDL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDL-FILLER          PIC X(33).
