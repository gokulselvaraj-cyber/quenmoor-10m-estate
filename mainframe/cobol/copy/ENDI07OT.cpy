      * ==================================================================
      * COPYBOOK : ENDI07OT - IBERIA1INLAND ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDI07OT.
           05  ENDI-REC-TYPE        PIC X(2).
           05  ENDI-ENDORSEMENT-NO        PIC X(12).
           05  ENDI-INLAND-REF            PIC X(12).
           05  ENDI-CURRENCY-CODE         PIC X(3).
           05  ENDI-BROKER-REF            PIC X(14).
           05  ENDI-CANCELLED-FLAG        PIC X.
           05  ENDI-STATUS-CODE           PIC X(3).
           05  ENDI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ENDI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ENDI-PORT-OF-DISCHARGE     PIC X(5).
           05  ENDI-CONTACT-EMAIL         PIC X(80).
           05  ENDI-FILLER          PIC X(21).
