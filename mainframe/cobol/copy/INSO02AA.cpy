      * ==================================================================
      * COPYBOOK : INSO02AA - NORDIC OFFSHORE INSPECTION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSO02AA.
           05  INSO-REC-TYPE        PIC X(2).
           05  INSO-INSPECTION-NO         PIC X(12).
           05  INSO-OFFSHORE-REF          PIC X(16).
           05  INSO-STATUS-CODE           PIC X(3).
           05  INSO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  INSO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INSO-CONTACT-EMAIL         PIC X(80).
           05  INSO-APPROVED-FLAG         PIC X.
           05  INSO-QUANTITY              PIC S9(9) COMP.
           05  INSO-PRIORITY              PIC S9(9) COMP.
           05  INSO-UPDATED-TS            PIC X(26).
           05  INSO-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSO-FILLER          PIC X(26).
