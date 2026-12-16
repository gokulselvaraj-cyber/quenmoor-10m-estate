      * ==================================================================
      * COPYBOOK : DEPT061L - APAC1TRANSIT DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPT061L.
           05  DEPT-REC-TYPE        PIC X(2).
           05  DEPT-DEPOT-NO              PIC X(12).
           05  DEPT-TRANSIT-REF           PIC X(12).
           05  DEPT-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  DEPT-BROKER-REF            PIC X(14).
           05  DEPT-CREATED-TS            PIC X(26).
           05  DEPT-CONTACT-EMAIL         PIC X(80).
           05  DEPT-PORT-OF-LOADING       PIC X(5).
           05  DEPT-CANCELLED-FLAG        PIC X.
           05  DEPT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  DEPT-PERIL-CODE            PIC X(4).
           05  DEPT-REMARKS               PIC X(120).
           05  DEPT-PORT-OF-DISCHARGE     PIC X(5).
           05  DEPT-VESSEL-NAME           PIC X(40).
           05  DEPT-FILLER          PIC X(25).
