      * ==================================================================
      * COPYBOOK : BINP03F4 - GULF PROJECT BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINP03F4.
           05  BINP-REC-TYPE        PIC X(2).
           05  BINP-BINDER-NO             PIC X(12).
           05  BINP-PROJECT-REF           PIC X(16).
           05  BINP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINP-QUANTITY              PIC S9(9) COMP.
           05  BINP-VOYAGE-REF            PIC X(16).
           05  BINP-STATUS-CODE           PIC X(3).
           05  BINP-VESSEL-NAME           PIC X(40).
           05  BINP-COUNTRY-CODE          PIC X(2).
           05  BINP-PORT-OF-LOADING       PIC X(5).
           05  BINP-SURVEYOR-REF          PIC X(12).
           05  BINP-FILLER          PIC X(32).
