      * ==================================================================
      * COPYBOOK : AUDM0478 - BALTIC MARINE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDM0478.
           05  AUDM-REC-TYPE        PIC X(2).
           05  AUDM-AUDIT-NO              PIC X(12).
           05  AUDM-MARINE-REF            PIC X(16).
           05  AUDM-QUANTITY              PIC S9(9) COMP.
           05  AUDM-CANCELLED-FLAG        PIC X.
           05  AUDM-PORT-OF-LOADING       PIC X(5).
           05  AUDM-PERIL-CODE            PIC X(4).
           05  AUDM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  AUDM-CARGO-CLASS           PIC X(4).
           05  AUDM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  AUDM-FILLER          PIC X(36).
