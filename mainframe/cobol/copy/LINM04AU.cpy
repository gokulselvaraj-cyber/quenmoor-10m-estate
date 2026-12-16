      * ==================================================================
      * COPYBOOK : LINM04AU - BALTIC MARINE LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINM04AU.
           05  LINM-REC-TYPE        PIC X(2).
           05  LINM-LINESLIP-NO           PIC X(12).
           05  LINM-MARINE-REF            PIC X(10).
           05  LINM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINM-VESSEL-NAME           PIC X(40).
           05  LINM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LINM-VOYAGE-REF            PIC X(16).
           05  LINM-STATUS-CODE           PIC X(3).
           05  LINM-LIEN-FLAG             PIC X.
           05  LINM-FILLER          PIC X(22).
