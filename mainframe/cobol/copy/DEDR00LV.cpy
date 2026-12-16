      * ==================================================================
      * COPYBOOK : DEDR00LV - EMEA REINSURANCE DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDR00LV.
           05  DEDR-REC-TYPE        PIC X(2).
           05  DEDR-DEDUCTIBLE-NO         PIC X(12).
           05  DEDR-REINSURANCE-REF       PIC X(16).
           05  DEDR-STATUS-CODE           PIC X(3).
           05  DEDR-VESSEL-NAME           PIC X(40).
           05  DEDR-PERIL-CODE            PIC X(4).
           05  DEDR-UPDATED-TS            PIC X(26).
           05  DEDR-CONTACT-EMAIL         PIC X(80).
           05  DEDR-LINE-COUNT            PIC S9(9) COMP.
           05  DEDR-PORT-OF-LOADING       PIC X(5).
           05  DEDR-FILLER          PIC X(35).
