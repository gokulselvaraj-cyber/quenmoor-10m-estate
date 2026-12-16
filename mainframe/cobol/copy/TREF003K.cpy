      * ==================================================================
      * COPYBOOK : TREF003K - FLEET TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREF003K.
           05  TREF-REC-TYPE        PIC X(2).
           05  TREF-TREATY-NO             PIC X(12).
           05  TREF-FLEET-REF             PIC X(16).
           05  TREF-PRIORITY              PIC S9(9) COMP.
           05  TREF-UPDATED-TS            PIC X(26).
           05  TREF-STATUS-CODE           PIC X(3).
           05  TREF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREF-CARGO-CLASS           PIC X(4).
           05  TREF-LIEN-FLAG             PIC X.
           05  TREF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TREF-REMARKS               PIC X(120).
           05  TREF-FILLER          PIC X(24).
