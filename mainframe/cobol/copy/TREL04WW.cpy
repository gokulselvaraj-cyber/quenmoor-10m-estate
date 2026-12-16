      * ==================================================================
      * COPYBOOK : TREL04WW - LEVANT LIABILITY TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREL04WW.
           05  TREL-REC-TYPE        PIC X(2).
           05  TREL-TREATY-NO             PIC X(12).
           05  TREL-LIABILITY-REF         PIC X(16).
           05  TREL-PORT-OF-DISCHARGE     PIC X(5).
           05  TREL-PORT-OF-LOADING       PIC X(5).
           05  TREL-CONTACT-EMAIL         PIC X(80).
           05  TREL-PRIORITY              PIC S9(9) COMP.
           05  TREL-PERIL-CODE            PIC X(4).
           05  TREL-BROKER-REF            PIC X(14).
           05  TREL-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TREL-LIEN-FLAG             PIC X.
           05  TREL-CREATED-TS            PIC X(26).
           05  TREL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TREL-FILLER          PIC X(24).
