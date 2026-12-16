      * ==================================================================
      * COPYBOOK : PERT01OV - AMER TRANSIT PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERT01OV.
           05  PERT-REC-TYPE        PIC X(2).
           05  PERT-PERIL-NO              PIC X(12).
           05  PERT-TRANSIT-REF           PIC X(12).
           05  PERT-CREATED-TS            PIC X(26).
           05  PERT-PORT-OF-LOADING       PIC X(5).
           05  PERT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PERT-CANCELLED-FLAG        PIC X.
           05  PERT-VESSEL-NAME           PIC X(40).
           05  PERT-TREATY-REF            PIC X(12).
           05  PERT-INSURED-NAME          PIC X(60).
           05  PERT-FILLER          PIC X(23).
