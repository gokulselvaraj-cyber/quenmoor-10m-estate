      * ==================================================================
      * COPYBOOK : ENDR01T5 - AMER REINSURANCE ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDR01T5.
           05  ENDR-REC-TYPE        PIC X(2).
           05  ENDR-ENDORSEMENT-NO        PIC X(12).
           05  ENDR-REINSURANCE-REF       PIC X(10).
           05  ENDR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ENDR-LINE-COUNT            PIC S9(9) COMP.
           05  ENDR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ENDR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ENDR-COUNTRY-CODE          PIC X(2).
           05  ENDR-CURRENCY-CODE         PIC X(3).
           05  ENDR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ENDR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDR-PRIORITY              PIC S9(9) COMP.
           05  ENDR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDR-PERIL-CODE            PIC X(4).
           05  ENDR-VOYAGE-REF            PIC X(16).
           05  ENDR-FILLER          PIC X(33).
