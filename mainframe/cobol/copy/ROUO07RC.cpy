      * ==================================================================
      * COPYBOOK : ROUO07RC - IBERIA1OFFSHORE ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUO07RC.
           05  ROUO-REC-TYPE        PIC X(2).
           05  ROUO-ROUTE-NO              PIC X(12).
           05  ROUO-OFFSHORE-REF          PIC X(10).
           05  ROUO-PORT-OF-DISCHARGE     PIC X(5).
           05  ROUO-PORT-OF-LOADING       PIC X(5).
           05  ROUO-PERIL-CODE            PIC X(4).
           05  ROUO-CREATED-BY            PIC X(12).
           05  ROUO-TREATY-REF            PIC X(12).
           05  ROUO-CONTACT-EMAIL         PIC X(80).
           05  ROUO-APPROVED-FLAG         PIC X.
           05  ROUO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ROUO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ROUO-UPDATED-TS            PIC X(26).
           05  ROUO-FILLER          PIC X(16).
