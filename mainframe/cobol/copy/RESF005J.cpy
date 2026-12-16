      * ==================================================================
      * COPYBOOK : RESF005J - FLEET RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESF005J.
           05  RESF-REC-TYPE        PIC X(2).
           05  RESF-RESERVE-NO            PIC X(12).
           05  RESF-FLEET-REF             PIC X(16).
           05  RESF-CREATED-BY            PIC X(12).
           05  RESF-CANCELLED-FLAG        PIC X.
           05  RESF-VESSEL-NAME           PIC X(40).
           05  RESF-REMARKS               PIC X(120).
           05  RESF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RESF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RESF-LIEN-FLAG             PIC X.
           05  RESF-UPDATED-TS            PIC X(26).
           05  RESF-FILLER          PIC X(23).
