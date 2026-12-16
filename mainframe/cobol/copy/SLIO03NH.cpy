      * ==================================================================
      * COPYBOOK : SLIO03NH - GULF OFFSHORE SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLIO03NH.
           05  SLIO-REC-TYPE        PIC X(2).
           05  SLIO-SLIP-NO               PIC X(12).
           05  SLIO-OFFSHORE-REF          PIC X(12).
           05  SLIO-LINE-COUNT            PIC S9(9) COMP.
           05  SLIO-CONTACT-EMAIL         PIC X(80).
           05  SLIO-VESSEL-NAME           PIC X(40).
           05  SLIO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  SLIO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SLIO-PORT-OF-LOADING       PIC X(5).
           05  SLIO-QUANTITY              PIC S9(9) COMP.
           05  SLIO-STATUS-CODE           PIC X(3).
           05  SLIO-FILLER          PIC X(21).
