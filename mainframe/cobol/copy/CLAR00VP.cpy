      * ==================================================================
      * COPYBOOK : CLAR00VP - EMEA REINSURANCE CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAR00VP.
           05  CLAR-REC-TYPE        PIC X(2).
           05  CLAR-CLAIM-NO              PIC X(12).
           05  CLAR-REINSURANCE-REF       PIC X(10).
           05  CLAR-PORT-OF-LOADING       PIC X(5).
           05  CLAR-TREATY-REF            PIC X(12).
           05  CLAR-COUNTRY-CODE          PIC X(2).
           05  CLAR-CREATED-TS            PIC X(26).
           05  CLAR-VESSEL-NAME           PIC X(40).
           05  CLAR-LIEN-FLAG             PIC X.
           05  CLAR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  CLAR-STATUS-CODE           PIC X(3).
           05  CLAR-FILLER          PIC X(29).
