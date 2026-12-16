      * ==================================================================
      * COPYBOOK : CONM007M - MARINE CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONM007M.
           05  CONM-REC-TYPE        PIC X(2).
           05  CONM-CONTAINER-NO          PIC X(12).
           05  CONM-MARINE-REF            PIC X(12).
           05  CONM-VOYAGE-REF            PIC X(16).
           05  CONM-APPROVED-FLAG         PIC X.
           05  CONM-PERIL-CODE            PIC X(4).
           05  CONM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CONM-QUANTITY              PIC S9(9) COMP.
           05  CONM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONM-BROKER-REF            PIC X(14).
           05  CONM-CONTACT-EMAIL         PIC X(80).
           05  CONM-FILLER          PIC X(26).
