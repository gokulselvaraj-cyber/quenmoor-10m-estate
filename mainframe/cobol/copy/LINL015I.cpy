      * ==================================================================
      * COPYBOOK : LINL015I - APAC LIABILITY LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINL015I.
           05  LINL-REC-TYPE        PIC X(2).
           05  LINL-LINESLIP-NO           PIC X(12).
           05  LINL-LIABILITY-REF         PIC X(12).
           05  LINL-INSURED-NAME          PIC X(60).
           05  LINL-LIEN-FLAG             PIC X.
           05  LINL-PRIORITY              PIC S9(9) COMP.
           05  LINL-APPROVED-FLAG         PIC X.
           05  LINL-COUNTRY-CODE          PIC X(2).
           05  LINL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  LINL-CANCELLED-FLAG        PIC X.
           05  LINL-PORT-OF-DISCHARGE     PIC X(5).
           05  LINL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINL-TREATY-REF            PIC X(12).
           05  LINL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINL-BROKER-REF            PIC X(14).
           05  LINL-FILLER          PIC X(22).
