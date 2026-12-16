      * ==================================================================
      * COPYBOOK : RATL02W4 - IBERIA LIABILITY RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATL02W4.
           05  RATL-REC-TYPE        PIC X(2).
           05  RATL-RATE-NO               PIC X(12).
           05  RATL-LIABILITY-REF         PIC X(10).
           05  RATL-REMARKS               PIC X(120).
           05  RATL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATL-PERIL-CODE            PIC X(4).
           05  RATL-LIEN-FLAG             PIC X.
           05  RATL-CONTACT-EMAIL         PIC X(80).
           05  RATL-SURVEYOR-REF          PIC X(12).
           05  RATL-CARGO-CLASS           PIC X(4).
           05  RATL-INSURED-NAME          PIC X(60).
           05  RATL-VESSEL-NAME           PIC X(40).
           05  RATL-FILLER          PIC X(20).
