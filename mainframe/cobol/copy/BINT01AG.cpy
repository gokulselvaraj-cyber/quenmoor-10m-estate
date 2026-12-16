      * ==================================================================
      * COPYBOOK : BINT01AG - APAC TRANSIT BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINT01AG.
           05  BINT-REC-TYPE        PIC X(2).
           05  BINT-BINDER-NO             PIC X(12).
           05  BINT-TRANSIT-REF           PIC X(10).
           05  BINT-PORT-OF-DISCHARGE     PIC X(5).
           05  BINT-STATUS-CODE           PIC X(3).
           05  BINT-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BINT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BINT-CONTACT-EMAIL         PIC X(80).
           05  BINT-CANCELLED-FLAG        PIC X.
           05  BINT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINT-FILLER          PIC X(32).
