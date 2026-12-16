      * ==================================================================
      * COPYBOOK : BORF001X - FLEET BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORF001X.
           05  BORF-REC-TYPE        PIC X(2).
           05  BORF-BORDEREAU-NO          PIC X(12).
           05  BORF-FLEET-REF             PIC X(10).
           05  BORF-PERIL-CODE            PIC X(4).
           05  BORF-CONTACT-EMAIL         PIC X(80).
           05  BORF-PRIORITY              PIC S9(9) COMP.
           05  BORF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BORF-STATUS-CODE           PIC X(3).
           05  BORF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORF-INSURED-NAME          PIC X(60).
           05  BORF-VOYAGE-REF            PIC X(16).
           05  BORF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BORF-UPDATED-TS            PIC X(26).
           05  BORF-PORT-OF-DISCHARGE     PIC X(5).
           05  BORF-QUANTITY              PIC S9(9) COMP.
           05  BORF-FILLER          PIC X(37).
