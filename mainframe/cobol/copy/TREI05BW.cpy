      * ==================================================================
      * COPYBOOK : TREI05BW - EMEA1INLAND TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREI05BW.
           05  TREI-REC-TYPE        PIC X(2).
           05  TREI-TREATY-NO             PIC X(12).
           05  TREI-INLAND-REF            PIC X(10).
           05  TREI-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  TREI-APPROVED-FLAG         PIC X.
           05  TREI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  TREI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  TREI-BROKER-REF            PIC X(14).
           05  TREI-EXPIRY-DATE           PIC 9(8).
           05  TREI-EXPIRY-DATE-R REDEFINES TREI-EXPIRY-DATE.
               10  TREI-YYYY  PIC 9(4).
               10  TREI-MM    PIC 99.
               10  TREI-DD    PIC 99.
           05  TREI-CREATED-BY            PIC X(12).
           05  TREI-PORT-OF-LOADING       PIC X(5).
           05  TREI-VESSEL-NAME           PIC X(40).
           05  TREI-FILLER          PIC X(36).
