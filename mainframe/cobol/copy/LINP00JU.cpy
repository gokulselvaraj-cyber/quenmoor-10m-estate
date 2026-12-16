      * ==================================================================
      * COPYBOOK : LINP00JU - PROJECT LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINP00JU.
           05  LINP-REC-TYPE        PIC X(2).
           05  LINP-LINESLIP-NO           PIC X(12).
           05  LINP-PROJECT-REF           PIC X(16).
           05  LINP-CANCELLED-FLAG        PIC X.
           05  LINP-QUANTITY              PIC S9(9) COMP.
           05  LINP-VOYAGE-REF            PIC X(16).
           05  LINP-TREATY-REF            PIC X(12).
           05  LINP-VESSEL-NAME           PIC X(40).
           05  LINP-PORT-OF-DISCHARGE     PIC X(5).
           05  LINP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINP-BROKER-REF            PIC X(14).
           05  LINP-CARGO-CLASS           PIC X(4).
           05  LINP-CREATED-TS            PIC X(26).
           05  LINP-FILLER          PIC X(34).
