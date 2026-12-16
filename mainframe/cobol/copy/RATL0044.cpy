      * ==================================================================
      * COPYBOOK : RATL0044 - LIABILITY RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATL0044.
           05  RATL-REC-TYPE        PIC X(2).
           05  RATL-RATE-NO               PIC X(12).
           05  RATL-LIABILITY-REF         PIC X(10).
           05  RATL-VESSEL-NAME           PIC X(40).
           05  RATL-PORT-OF-LOADING       PIC X(5).
           05  RATL-CURRENCY-CODE         PIC X(3).
           05  RATL-CONTACT-EMAIL         PIC X(80).
           05  RATL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RATL-UPDATED-TS            PIC X(26).
           05  RATL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RATL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RATL-FILLER          PIC X(20).
