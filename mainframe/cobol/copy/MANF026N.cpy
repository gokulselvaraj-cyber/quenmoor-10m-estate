      * ==================================================================
      * COPYBOOK : MANF026N - AMER FLEET MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANF026N.
           05  MANF-REC-TYPE        PIC X(2).
           05  MANF-MANIFEST-NO           PIC X(12).
           05  MANF-FLEET-REF             PIC X(16).
           05  MANF-QUANTITY              PIC S9(9) COMP.
           05  MANF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  MANF-TREATY-REF            PIC X(12).
           05  MANF-CURRENCY-CODE         PIC X(3).
           05  MANF-PERIL-CODE            PIC X(4).
           05  MANF-PORT-OF-DISCHARGE     PIC X(5).
           05  MANF-CANCELLED-FLAG        PIC X.
           05  MANF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANF-UPDATED-TS            PIC X(26).
           05  MANF-PRIORITY              PIC S9(9) COMP.
           05  MANF-FILLER          PIC X(39).
