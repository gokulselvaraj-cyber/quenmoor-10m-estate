      * ==================================================================
      * COPYBOOK : LINP01NU - APAC PROJECT LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINP01NU.
           05  LINP-REC-TYPE        PIC X(2).
           05  LINP-LINESLIP-NO           PIC X(12).
           05  LINP-PROJECT-REF           PIC X(16).
           05  LINP-CURRENCY-CODE         PIC X(3).
           05  LINP-VESSEL-NAME           PIC X(40).
           05  LINP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LINP-PORT-OF-LOADING       PIC X(5).
           05  LINP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  LINP-PERIL-CODE            PIC X(4).
           05  LINP-PRIORITY              PIC S9(9) COMP.
           05  LINP-CONTACT-EMAIL         PIC X(80).
           05  LINP-QUANTITY              PIC S9(9) COMP.
           05  LINP-TREATY-REF            PIC X(12).
           05  LINP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINP-FILLER          PIC X(34).
