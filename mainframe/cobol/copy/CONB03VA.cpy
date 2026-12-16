      * ==================================================================
      * COPYBOOK : CONB03VA - GULF BROKER CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONB03VA.
           05  CONB-REC-TYPE        PIC X(2).
           05  CONB-CONTAINER-NO          PIC X(12).
           05  CONB-BROKER-REF            PIC X(12).
           05  CONB-CARGO-CLASS           PIC X(4).
           05  CONB-TREATY-REF            PIC X(12).
           05  CONB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONB-COUNTRY-CODE          PIC X(2).
           05  CONB-VOYAGE-REF            PIC X(16).
           05  CONB-PERIL-CODE            PIC X(4).
           05  CONB-STATUS-CODE           PIC X(3).
           05  CONB-FILLER          PIC X(38).
