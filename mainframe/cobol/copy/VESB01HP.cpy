      * ==================================================================
      * COPYBOOK : VESB01HP - APAC BROKER VESSEL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VESB01HP.
           05  VESB-REC-TYPE        PIC X(2).
           05  VESB-VESSEL-NO             PIC X(12).
           05  VESB-BROKER-REF            PIC X(16).
           05  VESB-STATUS-CODE           PIC X(3).
           05  VESB-INSURED-NAME          PIC X(60).
           05  VESB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  VESB-PRIORITY              PIC S9(9) COMP.
           05  VESB-UPDATED-TS            PIC X(26).
           05  VESB-TREATY-REF            PIC X(12).
           05  VESB-VESSEL-NAME           PIC X(40).
           05  VESB-REMARKS               PIC X(120).
           05  VESB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VESB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VESB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  VESB-LIEN-FLAG             PIC X.
           05  VESB-FILLER          PIC X(29).
