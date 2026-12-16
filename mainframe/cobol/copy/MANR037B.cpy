      * ==================================================================
      * COPYBOOK : MANR037B - IBERIA REINSURANCE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANR037B.
           05  MANR-REC-TYPE        PIC X(2).
           05  MANR-MANIFEST-NO           PIC X(12).
           05  MANR-REINSURANCE-REF       PIC X(12).
           05  MANR-STATUS-CODE           PIC X(3).
           05  MANR-PRIORITY              PIC S9(9) COMP.
           05  MANR-PERIL-CODE            PIC X(4).
           05  MANR-REMARKS               PIC X(120).
           05  MANR-CANCELLED-FLAG        PIC X.
           05  MANR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  MANR-VESSEL-NAME           PIC X(40).
           05  MANR-FILLER          PIC X(39).
