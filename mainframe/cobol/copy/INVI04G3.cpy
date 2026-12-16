      * ==================================================================
      * COPYBOOK : INVI04G3 - LEVANT INLAND INVOICE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INVI04G3.
           05  INVI-REC-TYPE        PIC X(2).
           05  INVI-INVOICE-NO            PIC X(12).
           05  INVI-INLAND-REF            PIC X(12).
           05  INVI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INVI-PRIORITY              PIC S9(9) COMP.
           05  INVI-CONTACT-EMAIL         PIC X(80).
           05  INVI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INVI-CREATED-TS            PIC X(26).
           05  INVI-APPROVED-FLAG         PIC X.
           05  INVI-REMARKS               PIC X(120).
           05  INVI-LINE-COUNT            PIC S9(9) COMP.
           05  INVI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INVI-PORT-OF-DISCHARGE     PIC X(5).
           05  INVI-FILLER          PIC X(19).
