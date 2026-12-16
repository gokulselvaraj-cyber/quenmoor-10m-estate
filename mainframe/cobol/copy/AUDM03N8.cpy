      * ==================================================================
      * COPYBOOK : AUDM03N8 - GULF MARINE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDM03N8.
           05  AUDM-REC-TYPE        PIC X(2).
           05  AUDM-AUDIT-NO              PIC X(12).
           05  AUDM-MARINE-REF            PIC X(12).
           05  AUDM-STATUS-CODE           PIC X(3).
           05  AUDM-PORT-OF-LOADING       PIC X(5).
           05  AUDM-PORT-OF-DISCHARGE     PIC X(5).
           05  AUDM-CONTACT-EMAIL         PIC X(80).
           05  AUDM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  AUDM-CANCELLED-FLAG        PIC X.
           05  AUDM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  AUDM-QUANTITY              PIC S9(9) COMP.
           05  AUDM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  AUDM-UPDATED-TS            PIC X(26).
           05  AUDM-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  AUDM-APPROVED-FLAG         PIC X.
           05  AUDM-FILLER          PIC X(36).
