      * ==================================================================
      * COPYBOOK : ACCP048Y - BALTIC PROJECT ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCP048Y.
           05  ACCP-REC-TYPE        PIC X(2).
           05  ACCP-ACCUMULATION-NO       PIC X(12).
           05  ACCP-PROJECT-REF           PIC X(16).
           05  ACCP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ACCP-LIEN-FLAG             PIC X.
           05  ACCP-PORT-OF-DISCHARGE     PIC X(5).
           05  ACCP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ACCP-BROKER-REF            PIC X(14).
           05  ACCP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ACCP-PORT-OF-LOADING       PIC X(5).
           05  ACCP-STATUS-CODE           PIC X(3).
           05  ACCP-FILLER          PIC X(26).
