      * ==================================================================
      * COPYBOOK : CONR072O - NORDIC1REINSURANCE CONDITION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONR072O.
           05  CONR-REC-TYPE        PIC X(2).
           05  CONR-CONDITION-NO          PIC X(12).
           05  CONR-REINSURANCE-REF       PIC X(16).
           05  CONR-TREATY-REF            PIC X(12).
           05  CONR-SURVEYOR-REF          PIC X(12).
           05  CONR-STATUS-CODE           PIC X(3).
           05  CONR-REMARKS               PIC X(120).
           05  CONR-VESSEL-NAME           PIC X(40).
           05  CONR-PORT-OF-LOADING       PIC X(5).
           05  CONR-APPROVED-FLAG         PIC X.
           05  CONR-PRIORITY              PIC S9(9) COMP.
           05  CONR-COUNTRY-CODE          PIC X(2).
           05  CONR-LINE-COUNT            PIC S9(9) COMP.
           05  CONR-CREATED-BY            PIC X(12).
           05  CONR-FILLER          PIC X(16).
