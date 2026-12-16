      * ==================================================================
      * COPYBOOK : DOCO04F0 - BALTIC OFFSHORE DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCO04F0.
           05  DOCO-REC-TYPE        PIC X(2).
           05  DOCO-DOCUMENT-NO           PIC X(12).
           05  DOCO-OFFSHORE-REF          PIC X(16).
           05  DOCO-UPDATED-TS            PIC X(26).
           05  DOCO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCO-PORT-OF-DISCHARGE     PIC X(5).
           05  DOCO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DOCO-VESSEL-NAME           PIC X(40).
           05  DOCO-TREATY-REF            PIC X(12).
           05  DOCO-LINE-COUNT            PIC S9(9) COMP.
           05  DOCO-FILLER          PIC X(28).
