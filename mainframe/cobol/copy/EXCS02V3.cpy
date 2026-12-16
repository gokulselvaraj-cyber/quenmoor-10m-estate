      * ==================================================================
      * COPYBOOK : EXCS02V3 - IBERIA STORAGE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCS02V3.
           05  EXCS-REC-TYPE        PIC X(2).
           05  EXCS-EXCESS-NO             PIC X(12).
           05  EXCS-STORAGE-REF           PIC X(12).
           05  EXCS-PERIL-CODE            PIC X(4).
           05  EXCS-PORT-OF-LOADING       PIC X(5).
           05  EXCS-VESSEL-NAME           PIC X(40).
           05  EXCS-LIEN-FLAG             PIC X.
           05  EXCS-PORT-OF-DISCHARGE     PIC X(5).
           05  EXCS-TREATY-REF            PIC X(12).
           05  EXCS-UPDATED-TS            PIC X(26).
           05  EXCS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  EXCS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCS-SURVEYOR-REF          PIC X(12).
           05  EXCS-FILLER          PIC X(31).
