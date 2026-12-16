      * ==================================================================
      * COPYBOOK : INCP00RP - EMEA PROJECT INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCP00RP.
           05  INCP-REC-TYPE        PIC X(2).
           05  INCP-INCIDENT-NO           PIC X(12).
           05  INCP-PROJECT-REF           PIC X(10).
           05  INCP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INCP-STATUS-CODE           PIC X(3).
           05  INCP-QUANTITY              PIC S9(9) COMP.
           05  INCP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INCP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCP-CREATED-TS            PIC X(26).
           05  INCP-LINE-COUNT            PIC S9(9) COMP.
           05  INCP-REMARKS               PIC X(120).
           05  INCP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  INCP-VESSEL-NAME           PIC X(40).
           05  INCP-BROKER-REF            PIC X(14).
           05  INCP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INCP-FILLER          PIC X(29).
