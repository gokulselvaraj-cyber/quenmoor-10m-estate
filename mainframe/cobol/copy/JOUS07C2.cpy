      * ==================================================================
      * COPYBOOK : JOUS07C2 - IBERIA1STORAGE JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUS07C2.
           05  JOUS-REC-TYPE        PIC X(2).
           05  JOUS-JOURNAL-NO            PIC X(12).
           05  JOUS-STORAGE-REF           PIC X(16).
           05  JOUS-BROKER-REF            PIC X(14).
           05  JOUS-APPROVED-FLAG         PIC X.
           05  JOUS-LINE-COUNT            PIC S9(9) COMP.
           05  JOUS-CREATED-BY            PIC X(12).
           05  JOUS-CARGO-CLASS           PIC X(4).
           05  JOUS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  JOUS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  JOUS-PORT-OF-LOADING       PIC X(5).
           05  JOUS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  JOUS-FILLER          PIC X(18).
