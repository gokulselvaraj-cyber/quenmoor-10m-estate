      * ==================================================================
      * COPYBOOK : EXCR05D1 - EMEA1REINSURANCE EXCLUSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCR05D1.
           05  EXCR-REC-TYPE        PIC X(2).
           05  EXCR-EXCLUSION-NO          PIC X(12).
           05  EXCR-REINSURANCE-REF       PIC X(10).
           05  EXCR-QUANTITY              PIC S9(9) COMP.
           05  EXCR-REMARKS               PIC X(120).
           05  EXCR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  EXCR-LINE-COUNT            PIC S9(9) COMP.
           05  EXCR-COUNTRY-CODE          PIC X(2).
           05  EXCR-CANCELLED-FLAG        PIC X.
           05  EXCR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  EXCR-VESSEL-NAME           PIC X(40).
           05  EXCR-TREATY-REF            PIC X(12).
           05  EXCR-APPROVED-FLAG         PIC X.
           05  EXCR-FILLER          PIC X(29).
