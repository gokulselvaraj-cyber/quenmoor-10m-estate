      * ==================================================================
      * COPYBOOK : INSR05HA - EMEA1REINSURANCE INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSR05HA.
           05  INSR-REC-TYPE        PIC X(2).
           05  INSR-INSPECTION-NO         PIC X(12).
           05  INSR-REINSURANCE-REF       PIC X(16).
           05  INSR-LIEN-FLAG             PIC X.
           05  INSR-VESSEL-NAME           PIC X(40).
           05  INSR-STATUS-CODE           PIC X(3).
           05  INSR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSR-PORT-OF-LOADING       PIC X(5).
           05  INSR-CANCELLED-FLAG        PIC X.
           05  INSR-VOYAGE-REF            PIC X(16).
           05  INSR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSR-FILLER          PIC X(38).
