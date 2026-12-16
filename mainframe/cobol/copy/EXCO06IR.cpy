      * ==================================================================
      * COPYBOOK : EXCO06IR - AMER1OFFSHORE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCO06IR.
           05  EXCO-REC-TYPE        PIC X(2).
           05  EXCO-EXCESS-NO             PIC X(12).
           05  EXCO-OFFSHORE-REF          PIC X(12).
           05  EXCO-INSURED-NAME          PIC X(60).
           05  EXCO-PORT-OF-LOADING       PIC X(5).
           05  EXCO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCO-CONTACT-EMAIL         PIC X(80).
           05  EXCO-VOYAGE-REF            PIC X(16).
           05  EXCO-PRIORITY              PIC S9(9) COMP.
           05  EXCO-QUANTITY              PIC S9(9) COMP.
           05  EXCO-FILLER          PIC X(19).
