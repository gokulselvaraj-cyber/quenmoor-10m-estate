      * ==================================================================
      * COPYBOOK : QUOL06AQ - AMER1LIABILITY QUOTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  QUOL06AQ.
           05  QUOL-REC-TYPE        PIC X(2).
           05  QUOL-QUOTE-NO              PIC X(12).
           05  QUOL-LIABILITY-REF         PIC X(12).
           05  QUOL-INSURED-NAME          PIC X(60).
           05  QUOL-PERIL-CODE            PIC X(4).
           05  QUOL-CREATED-BY            PIC X(12).
           05  QUOL-PORT-OF-DISCHARGE     PIC X(5).
           05  QUOL-LINE-COUNT            PIC S9(9) COMP.
           05  QUOL-CONTACT-EMAIL         PIC X(80).
           05  QUOL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  QUOL-VESSEL-NAME           PIC X(40).
           05  QUOL-FILLER          PIC X(18).
