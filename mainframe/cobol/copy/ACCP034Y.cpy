      * ==================================================================
      * COPYBOOK : ACCP034Y - IBERIA PROJECT ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCP034Y.
           05  ACCP-REC-TYPE        PIC X(2).
           05  ACCP-ACCUMULATION-NO       PIC X(12).
           05  ACCP-PROJECT-REF           PIC X(16).
           05  ACCP-PERIL-CODE            PIC X(4).
           05  ACCP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ACCP-VOYAGE-REF            PIC X(16).
           05  ACCP-PORT-OF-DISCHARGE     PIC X(5).
           05  ACCP-REMARKS               PIC X(120).
           05  ACCP-CREATED-TS            PIC X(26).
           05  ACCP-INSURED-NAME          PIC X(60).
           05  ACCP-PRIORITY              PIC S9(9) COMP.
           05  ACCP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCP-LIEN-FLAG             PIC X.
           05  ACCP-FILLER          PIC X(26).
