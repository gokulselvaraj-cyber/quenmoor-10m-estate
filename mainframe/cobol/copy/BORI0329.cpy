      * ==================================================================
      * COPYBOOK : BORI0329 - IBERIA INLAND BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORI0329.
           05  BORI-REC-TYPE        PIC X(2).
           05  BORI-BORDEREAU-NO          PIC X(12).
           05  BORI-INLAND-REF            PIC X(16).
           05  BORI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  BORI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORI-LIEN-FLAG             PIC X.
           05  BORI-PORT-OF-DISCHARGE     PIC X(5).
           05  BORI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BORI-TREATY-REF            PIC X(12).
           05  BORI-UPDATED-TS            PIC X(26).
           05  BORI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORI-FILLER          PIC X(25).
