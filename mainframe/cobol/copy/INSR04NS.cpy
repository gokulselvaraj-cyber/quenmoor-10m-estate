      * ==================================================================
      * COPYBOOK : INSR04NS - LEVANT REINSURANCE INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSR04NS.
           05  INSR-REC-TYPE        PIC X(2).
           05  INSR-INSTALMENT-NO         PIC X(12).
           05  INSR-REINSURANCE-REF       PIC X(12).
           05  INSR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSR-VESSEL-NAME           PIC X(40).
           05  INSR-INSURED-NAME          PIC X(60).
           05  INSR-LIEN-FLAG             PIC X.
           05  INSR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSR-TREATY-REF            PIC X(12).
           05  INSR-LINE-COUNT            PIC S9(9) COMP.
           05  INSR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSR-BROKER-REF            PIC X(14).
           05  INSR-FILLER          PIC X(32).
