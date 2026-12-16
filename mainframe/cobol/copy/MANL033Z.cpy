      * ==================================================================
      * COPYBOOK : MANL033Z - IBERIA LIABILITY MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANL033Z.
           05  MANL-REC-TYPE        PIC X(2).
           05  MANL-MANIFEST-NO           PIC X(12).
           05  MANL-LIABILITY-REF         PIC X(12).
           05  MANL-PORT-OF-DISCHARGE     PIC X(5).
           05  MANL-VOYAGE-REF            PIC X(16).
           05  MANL-CONTACT-EMAIL         PIC X(80).
           05  MANL-CREATED-BY            PIC X(12).
           05  MANL-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  MANL-REMARKS               PIC X(120).
           05  MANL-CREATED-TS            PIC X(26).
           05  MANL-FILLER          PIC X(39).
