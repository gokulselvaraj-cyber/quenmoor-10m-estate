      * ==================================================================
      * COPYBOOK : SALF02U9 - IBERIA FLEET SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALF02U9.
           05  SALF-REC-TYPE        PIC X(2).
           05  SALF-SALVAGE-NO            PIC X(12).
           05  SALF-FLEET-REF             PIC X(12).
           05  SALF-REMARKS               PIC X(120).
           05  SALF-UPDATED-TS            PIC X(26).
           05  SALF-STATUS-CODE           PIC X(3).
           05  SALF-CARGO-CLASS           PIC X(4).
           05  SALF-TREATY-REF            PIC X(12).
           05  SALF-VESSEL-NAME           PIC X(40).
           05  SALF-SURVEYOR-REF          PIC X(12).
           05  SALF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SALF-LINE-COUNT            PIC S9(9) COMP.
           05  SALF-PORT-OF-LOADING       PIC X(5).
           05  SALF-FILLER          PIC X(25).
