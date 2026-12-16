      * ==================================================================
      * COPYBOOK : INSP04JR - LEVANT PROJECT INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSP04JR.
           05  INSP-REC-TYPE        PIC X(2).
           05  INSP-INSURED-NO            PIC X(12).
           05  INSP-PROJECT-REF           PIC X(10).
           05  INSP-PRIORITY              PIC S9(9) COMP.
           05  INSP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSP-STATUS-CODE           PIC X(3).
           05  INSP-CARGO-CLASS           PIC X(4).
           05  INSP-UPDATED-TS            PIC X(26).
           05  INSP-CONTACT-EMAIL         PIC X(80).
           05  INSP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INSP-FILLER          PIC X(31).
