      * ==================================================================
      * COPYBOOK : CONF04GY - LEVANT FLEET CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONF04GY.
           05  CONF-REC-TYPE        PIC X(2).
           05  CONF-CONTAINER-NO          PIC X(12).
           05  CONF-FLEET-REF             PIC X(10).
           05  CONF-REMARKS               PIC X(120).
           05  CONF-STATUS-CODE           PIC X(3).
           05  CONF-VOYAGE-REF            PIC X(16).
           05  CONF-QUANTITY              PIC S9(9) COMP.
           05  CONF-LINE-COUNT            PIC S9(9) COMP.
           05  CONF-CREATED-BY            PIC X(12).
           05  CONF-PRIORITY              PIC S9(9) COMP.
           05  CONF-CARGO-CLASS           PIC X(4).
           05  CONF-CANCELLED-FLAG        PIC X.
           05  CONF-VESSEL-NAME           PIC X(40).
           05  CONF-CURRENCY-CODE         PIC X(3).
           05  CONF-FILLER          PIC X(26).
