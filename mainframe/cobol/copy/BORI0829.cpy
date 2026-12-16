      * ==================================================================
      * COPYBOOK : BORI0829 - GULF1INLAND BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORI0829.
           05  BORI-REC-TYPE        PIC X(2).
           05  BORI-BORDEREAU-NO          PIC X(12).
           05  BORI-INLAND-REF            PIC X(12).
           05  BORI-CONTACT-EMAIL         PIC X(80).
           05  BORI-BROKER-REF            PIC X(14).
           05  BORI-LINE-COUNT            PIC S9(9) COMP.
           05  BORI-PRIORITY              PIC S9(9) COMP.
           05  BORI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BORI-CANCELLED-FLAG        PIC X.
           05  BORI-PORT-OF-DISCHARGE     PIC X(5).
           05  BORI-FILLER          PIC X(25).
