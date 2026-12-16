      * ==================================================================
      * COPYBOOK : CURI03WR - BALTIC INLAND CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURI03WR.
           05  CURI-REC-TYPE        PIC X(2).
           05  CURI-CURRENCY-NO           PIC X(12).
           05  CURI-INLAND-REF            PIC X(12).
           05  CURI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CURI-CREATED-BY            PIC X(12).
           05  CURI-STATUS-CODE           PIC X(3).
           05  CURI-SURVEYOR-REF          PIC X(12).
           05  CURI-PORT-OF-DISCHARGE     PIC X(5).
           05  CURI-PERIL-CODE            PIC X(4).
           05  CURI-UPDATED-TS            PIC X(26).
           05  CURI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CURI-FILLER          PIC X(19).
