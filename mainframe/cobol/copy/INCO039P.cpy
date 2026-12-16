      * ==================================================================
      * COPYBOOK : INCO039P - IBERIA OFFSHORE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCO039P.
           05  INCO-REC-TYPE        PIC X(2).
           05  INCO-INCIDENT-NO           PIC X(12).
           05  INCO-OFFSHORE-REF          PIC X(10).
           05  INCO-UPDATED-TS            PIC X(26).
           05  INCO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCO-PORT-OF-LOADING       PIC X(5).
           05  INCO-LINE-COUNT            PIC S9(9) COMP.
           05  INCO-PERIL-CODE            PIC X(4).
           05  INCO-CREATED-BY            PIC X(12).
           05  INCO-CANCELLED-FLAG        PIC X.
           05  INCO-STATUS-CODE           PIC X(3).
           05  INCO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INCO-FILLER          PIC X(29).
