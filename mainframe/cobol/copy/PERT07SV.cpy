      * ==================================================================
      * COPYBOOK : PERT07SV - GULF1TRANSIT PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERT07SV.
           05  PERT-REC-TYPE        PIC X(2).
           05  PERT-PERIL-NO              PIC X(12).
           05  PERT-TRANSIT-REF           PIC X(12).
           05  PERT-CANCELLED-FLAG        PIC X.
           05  PERT-CREATED-BY            PIC X(12).
           05  PERT-VESSEL-NAME           PIC X(40).
           05  PERT-LINE-COUNT            PIC S9(9) COMP.
           05  PERT-SURVEYOR-REF          PIC X(12).
           05  PERT-CREATED-TS            PIC X(26).
           05  PERT-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  PERT-TREATY-REF            PIC X(12).
           05  PERT-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERT-PERIL-CODE            PIC X(4).
           05  PERT-FILLER          PIC X(23).
