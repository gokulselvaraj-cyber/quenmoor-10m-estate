      * ==================================================================
      * COPYBOOK : WARB06LZ - AMER1BROKER WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARB06LZ.
           05  WARB-REC-TYPE        PIC X(2).
           05  WARB-WARRANTY-NO           PIC X(12).
           05  WARB-BROKER-REF            PIC X(16).
           05  WARB-LIEN-FLAG             PIC X.
           05  WARB-TREATY-REF            PIC X(12).
           05  WARB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  WARB-VOYAGE-REF            PIC X(16).
           05  WARB-VESSEL-NAME           PIC X(40).
           05  WARB-CREATED-BY            PIC X(12).
           05  WARB-PORT-OF-LOADING       PIC X(5).
           05  WARB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARB-FILLER          PIC X(39).
