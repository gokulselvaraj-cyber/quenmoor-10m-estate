      * ==================================================================
      * COPYBOOK : RECF053W - EMEA1FLEET RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECF053W.
           05  RECF-REC-TYPE        PIC X(2).
           05  RECF-RECOVERY-NO           PIC X(12).
           05  RECF-FLEET-REF             PIC X(16).
           05  RECF-PORT-OF-LOADING       PIC X(5).
           05  RECF-CURRENCY-CODE         PIC X(3).
           05  RECF-COUNTRY-CODE          PIC X(2).
           05  RECF-INSURED-NAME          PIC X(60).
           05  RECF-PERIL-CODE            PIC X(4).
           05  RECF-LINE-COUNT            PIC S9(9) COMP.
           05  RECF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECF-FILLER          PIC X(36).
