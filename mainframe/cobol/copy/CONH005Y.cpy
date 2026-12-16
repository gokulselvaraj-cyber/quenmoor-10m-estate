      * ==================================================================
      * COPYBOOK : CONH005Y - HULL CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONH005Y.
           05  CONH-REC-TYPE        PIC X(2).
           05  CONH-CONTAINER-NO          PIC X(12).
           05  CONH-HULL-REF              PIC X(12).
           05  CONH-QUANTITY              PIC S9(9) COMP.
           05  CONH-CONTACT-EMAIL         PIC X(80).
           05  CONH-VESSEL-NAME           PIC X(40).
           05  CONH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONH-TREATY-REF            PIC X(12).
           05  CONH-BROKER-REF            PIC X(14).
           05  CONH-UPDATED-TS            PIC X(26).
           05  CONH-SETTLEMENT-DATE       PIC 9(8).
           05  CONH-SETTLEMENT-DATE-R REDEFINES CONH-SETTLEMENT-DATE.
               10  CONH-YYYY  PIC 9(4).
               10  CONH-MM    PIC 99.
               10  CONH-DD    PIC 99.
           05  CONH-PORT-OF-LOADING       PIC X(5).
           05  CONH-FILLER          PIC X(38).
