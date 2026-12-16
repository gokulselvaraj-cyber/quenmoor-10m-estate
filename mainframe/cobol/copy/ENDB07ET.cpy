      * ==================================================================
      * COPYBOOK : ENDB07ET - IBERIA1BROKER ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDB07ET.
           05  ENDB-REC-TYPE        PIC X(2).
           05  ENDB-ENDORSEMENT-NO        PIC X(12).
           05  ENDB-BROKER-REF            PIC X(12).
           05  ENDB-PERIL-CODE            PIC X(4).
           05  ENDB-QUANTITY              PIC S9(9) COMP.
           05  ENDB-PORT-OF-DISCHARGE     PIC X(5).
           05  ENDB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  ENDB-STATUS-CODE           PIC X(3).
           05  ENDB-CARGO-CLASS           PIC X(4).
           05  ENDB-SURVEYOR-REF          PIC X(12).
           05  ENDB-VESSEL-NAME           PIC X(40).
           05  ENDB-LIEN-FLAG             PIC X.
           05  ENDB-FILLER          PIC X(21).
