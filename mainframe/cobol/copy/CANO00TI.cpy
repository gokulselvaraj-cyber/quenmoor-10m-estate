      * ==================================================================
      * COPYBOOK : CANO00TI - EMEA OFFSHORE CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANO00TI.
           05  CANO-REC-TYPE        PIC X(2).
           05  CANO-CANCELLATION-NO       PIC X(12).
           05  CANO-OFFSHORE-REF          PIC X(12).
           05  CANO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CANO-LINE-COUNT            PIC S9(9) COMP.
           05  CANO-PRIORITY              PIC S9(9) COMP.
           05  CANO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CANO-CURRENCY-CODE         PIC X(3).
           05  CANO-VOYAGE-REF            PIC X(16).
           05  CANO-LIEN-FLAG             PIC X.
           05  CANO-FILLER          PIC X(22).
