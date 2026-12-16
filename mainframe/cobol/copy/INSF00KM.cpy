      * ==================================================================
      * COPYBOOK : INSF00KM - EMEA FLEET INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSF00KM.
           05  INSF-REC-TYPE        PIC X(2).
           05  INSF-INSPECTION-NO         PIC X(12).
           05  INSF-FLEET-REF             PIC X(10).
           05  INSF-PERIL-CODE            PIC X(4).
           05  INSF-PRIORITY              PIC S9(9) COMP.
           05  INSF-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSF-APPROVED-FLAG         PIC X.
           05  INSF-PORT-OF-DISCHARGE     PIC X(5).
           05  INSF-PORT-OF-LOADING       PIC X(5).
           05  INSF-STATUS-CODE           PIC X(3).
           05  INSF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INSF-FILLER          PIC X(38).
