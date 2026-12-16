      * ==================================================================
      * COPYBOOK : RENI01LT - APAC INLAND RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENI01LT.
           05  RENI-REC-TYPE        PIC X(2).
           05  RENI-RENEWAL-NO            PIC X(12).
           05  RENI-INLAND-REF            PIC X(16).
           05  RENI-CANCELLED-FLAG        PIC X.
           05  RENI-PORT-OF-LOADING       PIC X(5).
           05  RENI-PRIORITY              PIC S9(9) COMP.
           05  RENI-TREATY-REF            PIC X(12).
           05  RENI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RENI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RENI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RENI-FILLER          PIC X(33).
