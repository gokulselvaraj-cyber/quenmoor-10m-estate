      * ==================================================================
      * COPYBOOK : PREB06V5 - NORDIC1BROKER PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREB06V5.
           05  PREB-REC-TYPE        PIC X(2).
           05  PREB-PREMIUM-NO            PIC X(12).
           05  PREB-BROKER-REF            PIC X(16).
           05  PREB-CANCELLED-FLAG        PIC X.
           05  PREB-CONTACT-EMAIL         PIC X(80).
           05  PREB-LINE-COUNT            PIC S9(9) COMP.
           05  PREB-STATUS-CODE           PIC X(3).
           05  PREB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PREB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PREB-SURVEYOR-REF          PIC X(12).
           05  PREB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PREB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  PREB-TREATY-REF            PIC X(12).
           05  PREB-FILLER          PIC X(33).
