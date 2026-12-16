      * ==================================================================
      * COPYBOOK : CESL00JV - LIABILITY CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESL00JV.
           05  CESL-REC-TYPE        PIC X(2).
           05  CESL-CESSION-NO            PIC X(12).
           05  CESL-LIABILITY-REF         PIC X(16).
           05  CESL-PRIORITY              PIC S9(9) COMP.
           05  CESL-BROKER-REF            PIC X(14).
           05  CESL-CONTACT-EMAIL         PIC X(80).
           05  CESL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CESL-CURRENCY-CODE         PIC X(3).
           05  CESL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESL-PORT-OF-DISCHARGE     PIC X(5).
           05  CESL-FILLER          PIC X(35).
