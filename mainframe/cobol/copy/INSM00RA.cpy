      * ==================================================================
      * COPYBOOK : INSM00RA - EMEA MARINE INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSM00RA.
           05  INSM-REC-TYPE        PIC X(2).
           05  INSM-INSPECTION-NO         PIC X(12).
           05  INSM-MARINE-REF            PIC X(16).
           05  INSM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSM-CONTACT-EMAIL         PIC X(80).
           05  INSM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSM-APPROVED-FLAG         PIC X.
           05  INSM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  INSM-PERIL-CODE            PIC X(4).
           05  INSM-VESSEL-NAME           PIC X(40).
           05  INSM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSM-FILLER          PIC X(38).
