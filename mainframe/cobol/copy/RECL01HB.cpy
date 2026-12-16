      * ==================================================================
      * COPYBOOK : RECL01HB - APAC LIABILITY RECONCILIATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECL01HB.
           05  RECL-REC-TYPE        PIC X(2).
           05  RECL-RECONCILIATION-NO     PIC X(12).
           05  RECL-LIABILITY-REF         PIC X(12).
           05  RECL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RECL-COUNTRY-CODE          PIC X(2).
           05  RECL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECL-PORT-OF-DISCHARGE     PIC X(5).
           05  RECL-CONTACT-EMAIL         PIC X(80).
           05  RECL-LINE-COUNT            PIC S9(9) COMP.
           05  RECL-QUANTITY              PIC S9(9) COMP.
           05  RECL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RECL-FILLER          PIC X(39).
