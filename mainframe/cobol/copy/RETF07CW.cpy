      * ==================================================================
      * COPYBOOK : RETF07CW - IBERIA1FLEET RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETF07CW.
           05  RETF-REC-TYPE        PIC X(2).
           05  RETF-RETROCESSION-NO       PIC X(12).
           05  RETF-FLEET-REF             PIC X(12).
           05  RETF-UPDATED-TS            PIC X(26).
           05  RETF-VESSEL-NAME           PIC X(40).
           05  RETF-CREATED-BY            PIC X(12).
           05  RETF-INSURED-NAME          PIC X(60).
           05  RETF-PORT-OF-LOADING       PIC X(5).
           05  RETF-LINE-COUNT            PIC S9(9) COMP.
           05  RETF-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RETF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RETF-STATUS-CODE           PIC X(3).
           05  RETF-FILLER          PIC X(24).
