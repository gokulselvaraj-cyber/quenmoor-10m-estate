      * ==================================================================
      * COPYBOOK : INCP057P - EMEA1PROJECT INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCP057P.
           05  INCP-REC-TYPE        PIC X(2).
           05  INCP-INCIDENT-NO           PIC X(12).
           05  INCP-PROJECT-REF           PIC X(16).
           05  INCP-VESSEL-NAME           PIC X(40).
           05  INCP-PORT-OF-LOADING       PIC X(5).
           05  INCP-COUNTRY-CODE          PIC X(2).
           05  INCP-STATUS-CODE           PIC X(3).
           05  INCP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCP-PERIL-CODE            PIC X(4).
           05  INCP-CURRENCY-CODE         PIC X(3).
           05  INCP-CREATED-BY            PIC X(12).
           05  INCP-FILLER          PIC X(29).
