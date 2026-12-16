      * ==================================================================
      * COPYBOOK : TREF067K - AMER1FLEET TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREF067K.
           05  TREF-REC-TYPE        PIC X(2).
           05  TREF-TREATY-NO             PIC X(12).
           05  TREF-FLEET-REF             PIC X(16).
           05  TREF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TREF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TREF-TREATY-REF            PIC X(12).
           05  TREF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TREF-CONTACT-EMAIL         PIC X(80).
           05  TREF-VOYAGE-REF            PIC X(16).
           05  TREF-CURRENCY-CODE         PIC X(3).
           05  TREF-REMARKS               PIC X(120).
           05  TREF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TREF-STATUS-CODE           PIC X(3).
           05  TREF-FILLER          PIC X(24).
