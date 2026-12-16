      * ==================================================================
      * COPYBOOK : BORR02QL - NORDIC REINSURANCE BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORR02QL.
           05  BORR-REC-TYPE        PIC X(2).
           05  BORR-BORDEREAU-NO          PIC X(12).
           05  BORR-REINSURANCE-REF       PIC X(16).
           05  BORR-STATUS-CODE           PIC X(3).
           05  BORR-SURVEYOR-REF          PIC X(12).
           05  BORR-CREATED-TS            PIC X(26).
           05  BORR-APPROVED-FLAG         PIC X.
           05  BORR-PERIL-CODE            PIC X(4).
           05  BORR-PORT-OF-LOADING       PIC X(5).
           05  BORR-CONTACT-EMAIL         PIC X(80).
           05  BORR-TREATY-REF            PIC X(12).
           05  BORR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BORR-REMARKS               PIC X(120).
           05  BORR-LINE-COUNT            PIC S9(9) COMP.
           05  BORR-FILLER          PIC X(37).
