      * ==================================================================
      * COPYBOOK : LINB04MI - LEVANT BROKER LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINB04MI.
           05  LINB-REC-TYPE        PIC X(2).
           05  LINB-LINESLIP-NO           PIC X(12).
           05  LINB-BROKER-REF            PIC X(16).
           05  LINB-VOYAGE-REF            PIC X(16).
           05  LINB-CONTACT-EMAIL         PIC X(80).
           05  LINB-TREATY-REF            PIC X(12).
           05  LINB-REMARKS               PIC X(120).
           05  LINB-STATUS-CODE           PIC X(3).
           05  LINB-PORT-OF-DISCHARGE     PIC X(5).
           05  LINB-INSURED-NAME          PIC X(60).
           05  LINB-CREATED-TS            PIC X(26).
           05  LINB-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  LINB-PORT-OF-LOADING       PIC X(5).
           05  LINB-CANCELLED-FLAG        PIC X.
           05  LINB-PERIL-CODE            PIC X(4).
           05  LINB-FILLER          PIC X(34).
