      * ==================================================================
      * COPYBOOK : PREI05H5 - EMEA1INLAND PREMIUM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PREI05H5.
           05  PREI-REC-TYPE        PIC X(2).
           05  PREI-PREMIUM-NO            PIC X(12).
           05  PREI-INLAND-REF            PIC X(12).
           05  PREI-BROKER-REF            PIC X(14).
           05  PREI-PERIL-CODE            PIC X(4).
           05  PREI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PREI-UPDATED-TS            PIC X(26).
           05  PREI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PREI-APPROVED-FLAG         PIC X.
           05  PREI-PORT-OF-LOADING       PIC X(5).
           05  PREI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  PREI-CANCELLED-FLAG        PIC X.
           05  PREI-FILLER          PIC X(33).
