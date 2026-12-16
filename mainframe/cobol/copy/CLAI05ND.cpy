      * ==================================================================
      * COPYBOOK : CLAI05ND - APAC1INLAND CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAI05ND.
           05  CLAI-REC-TYPE        PIC X(2).
           05  CLAI-CLAIM-NO              PIC X(12).
           05  CLAI-INLAND-REF            PIC X(10).
           05  CLAI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CLAI-CONTACT-EMAIL         PIC X(80).
           05  CLAI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAI-CREATED-BY            PIC X(12).
           05  CLAI-REMARKS               PIC X(120).
           05  CLAI-LINE-COUNT            PIC S9(9) COMP.
           05  CLAI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAI-FILLER          PIC X(17).
