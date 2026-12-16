      * ==================================================================
      * COPYBOOK : BORR05IL - EMEA1REINSURANCE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORR05IL.
           05  BORR-REC-TYPE        PIC X(2).
           05  BORR-BORDEREAU-NO          PIC X(12).
           05  BORR-REINSURANCE-REF       PIC X(10).
           05  BORR-APPROVED-FLAG         PIC X.
           05  BORR-STATUS-CODE           PIC X(3).
           05  BORR-INSURED-NAME          PIC X(60).
           05  BORR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BORR-PERIL-CODE            PIC X(4).
           05  BORR-SURVEYOR-REF          PIC X(12).
           05  BORR-CANCELLED-FLAG        PIC X.
           05  BORR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BORR-REMARKS               PIC X(120).
           05  BORR-FILLER          PIC X(37).
