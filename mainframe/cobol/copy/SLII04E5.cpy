      * ==================================================================
      * COPYBOOK : SLII04E5 - BALTIC INLAND SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLII04E5.
           05  SLII-REC-TYPE        PIC X(2).
           05  SLII-SLIP-NO               PIC X(12).
           05  SLII-INLAND-REF            PIC X(16).
           05  SLII-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SLII-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SLII-LIEN-FLAG             PIC X.
           05  SLII-PRIORITY              PIC S9(9) COMP.
           05  SLII-APPROVED-FLAG         PIC X.
           05  SLII-PORT-OF-DISCHARGE     PIC X(5).
           05  SLII-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SLII-FILLER          PIC X(21).
