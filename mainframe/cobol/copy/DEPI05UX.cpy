      * ==================================================================
      * COPYBOOK : DEPI05UX - APAC1INLAND DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPI05UX.
           05  DEPI-REC-TYPE        PIC X(2).
           05  DEPI-DEPOT-NO              PIC X(12).
           05  DEPI-INLAND-REF            PIC X(12).
           05  DEPI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEPI-SURVEYOR-REF          PIC X(12).
           05  DEPI-CURRENCY-CODE         PIC X(3).
           05  DEPI-CANCELLED-FLAG        PIC X.
           05  DEPI-APPROVED-FLAG         PIC X.
           05  DEPI-VESSEL-NAME           PIC X(40).
           05  DEPI-STATUS-CODE           PIC X(3).
           05  DEPI-FILLER          PIC X(25).
