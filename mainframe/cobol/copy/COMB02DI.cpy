      * ==================================================================
      * COPYBOOK : COMB02DI - NORDIC BROKER COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMB02DI.
           05  COMB-REC-TYPE        PIC X(2).
           05  COMB-COMMISSION-NO         PIC X(12).
           05  COMB-BROKER-REF            PIC X(16).
           05  COMB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  COMB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  COMB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMB-INSURED-NAME          PIC X(60).
           05  COMB-CONTACT-EMAIL         PIC X(80).
           05  COMB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COMB-LINE-COUNT            PIC S9(9) COMP.
           05  COMB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  COMB-VESSEL-NAME           PIC X(40).
           05  COMB-FILLER          PIC X(22).
