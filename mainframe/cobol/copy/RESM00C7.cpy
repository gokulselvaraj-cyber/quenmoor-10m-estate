      * ==================================================================
      * COPYBOOK : RESM00C7 - MARINE RESERVE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RESM00C7.
           05  RESM-REC-TYPE        PIC X(2).
           05  RESM-RESERVE-NO            PIC X(12).
           05  RESM-MARINE-REF            PIC X(16).
           05  RESM-VESSEL-NAME           PIC X(40).
           05  RESM-STATUS-CODE           PIC X(3).
           05  RESM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RESM-TREATY-REF            PIC X(12).
           05  RESM-CANCELLED-FLAG        PIC X.
           05  RESM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RESM-LIEN-FLAG             PIC X.
           05  RESM-FILLER          PIC X(23).
