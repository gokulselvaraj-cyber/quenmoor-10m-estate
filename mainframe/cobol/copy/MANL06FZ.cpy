      * ==================================================================
      * COPYBOOK : MANL06FZ - AMER1LIABILITY MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANL06FZ.
           05  MANL-REC-TYPE        PIC X(2).
           05  MANL-MANIFEST-NO           PIC X(12).
           05  MANL-LIABILITY-REF         PIC X(10).
           05  MANL-QUANTITY              PIC S9(9) COMP.
           05  MANL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  MANL-CREATED-BY            PIC X(12).
           05  MANL-CANCELLED-FLAG        PIC X.
           05  MANL-APPROVED-FLAG         PIC X.
           05  MANL-PRIORITY              PIC S9(9) COMP.
           05  MANL-BROKER-REF            PIC X(14).
           05  MANL-PORT-OF-LOADING       PIC X(5).
           05  MANL-VESSEL-NAME           PIC X(40).
           05  MANL-FILLER          PIC X(39).
