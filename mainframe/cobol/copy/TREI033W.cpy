      * ==================================================================
      * COPYBOOK : TREI033W - IBERIA INLAND TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREI033W.
           05  TREI-REC-TYPE        PIC X(2).
           05  TREI-TREATY-NO             PIC X(12).
           05  TREI-INLAND-REF            PIC X(10).
           05  TREI-TREATY-REF            PIC X(12).
           05  TREI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  TREI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TREI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TREI-COUNTRY-CODE          PIC X(2).
           05  TREI-PORT-OF-LOADING       PIC X(5).
           05  TREI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  TREI-APPROVED-FLAG         PIC X.
           05  TREI-CURRENCY-CODE         PIC X(3).
           05  TREI-FILLER          PIC X(36).
