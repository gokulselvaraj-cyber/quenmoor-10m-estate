      * ==================================================================
      * COPYBOOK : INSP00WA - EMEA PROJECT INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSP00WA.
           05  INSP-REC-TYPE        PIC X(2).
           05  INSP-INSPECTION-NO         PIC X(12).
           05  INSP-PROJECT-REF           PIC X(12).
           05  INSP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSP-INSURED-NAME          PIC X(60).
           05  INSP-CARGO-CLASS           PIC X(4).
           05  INSP-CONTACT-EMAIL         PIC X(80).
           05  INSP-CREATED-TS            PIC X(26).
           05  INSP-PORT-OF-LOADING       PIC X(5).
           05  INSP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSP-FILLER          PIC X(26).
