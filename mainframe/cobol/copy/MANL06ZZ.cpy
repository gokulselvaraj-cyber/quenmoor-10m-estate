      * ==================================================================
      * COPYBOOK : MANL06ZZ - NORDIC1LIABILITY MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANL06ZZ.
           05  MANL-REC-TYPE        PIC X(2).
           05  MANL-MANIFEST-NO           PIC X(12).
           05  MANL-LIABILITY-REF         PIC X(12).
           05  MANL-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANL-PRIORITY              PIC S9(9) COMP.
           05  MANL-BROKER-REF            PIC X(14).
           05  MANL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  MANL-CREATED-BY            PIC X(12).
           05  MANL-VOYAGE-REF            PIC X(16).
           05  MANL-TREATY-REF            PIC X(12).
           05  MANL-REMARKS               PIC X(120).
           05  MANL-FILLER          PIC X(39).
