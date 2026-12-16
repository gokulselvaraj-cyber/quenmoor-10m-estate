      * ==================================================================
      * COPYBOOK : INCP04NP - LEVANT PROJECT INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCP04NP.
           05  INCP-REC-TYPE        PIC X(2).
           05  INCP-INCIDENT-NO           PIC X(12).
           05  INCP-PROJECT-REF           PIC X(16).
           05  INCP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INCP-CURRENCY-CODE         PIC X(3).
           05  INCP-LIEN-FLAG             PIC X.
           05  INCP-BROKER-REF            PIC X(14).
           05  INCP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INCP-VESSEL-NAME           PIC X(40).
           05  INCP-PORT-OF-DISCHARGE     PIC X(5).
           05  INCP-SURVEYOR-REF          PIC X(12).
           05  INCP-FILLER          PIC X(29).
