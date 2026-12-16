      * ==================================================================
      * COPYBOOK : RESO03J7 - GULF OFFSHORE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESO03J7.
           05  RESO-REC-TYPE        PIC X(2).
           05  RESO-RESERVE-NO            PIC X(12).
           05  RESO-OFFSHORE-REF          PIC X(12).
           05  RESO-QUANTITY              PIC S9(9) COMP.
           05  RESO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RESO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RESO-LIEN-FLAG             PIC X.
           05  RESO-UPDATED-TS            PIC X(26).
           05  RESO-INSURED-NAME          PIC X(60).
           05  RESO-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RESO-VESSEL-NAME           PIC X(40).
           05  RESO-TREATY-REF            PIC X(12).
           05  RESO-FILLER          PIC X(35).
