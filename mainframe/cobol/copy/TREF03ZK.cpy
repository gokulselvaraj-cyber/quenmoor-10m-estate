      * ==================================================================
      * COPYBOOK : TREF03ZK - BALTIC FLEET TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREF03ZK.
           05  TREF-REC-TYPE        PIC X(2).
           05  TREF-TREATY-NO             PIC X(12).
           05  TREF-FLEET-REF             PIC X(12).
           05  TREF-CONTACT-EMAIL         PIC X(80).
           05  TREF-PERIL-CODE            PIC X(4).
           05  TREF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TREF-STATUS-CODE           PIC X(3).
           05  TREF-LINE-COUNT            PIC S9(9) COMP.
           05  TREF-SURVEYOR-REF          PIC X(12).
           05  TREF-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TREF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TREF-FILLER          PIC X(24).
