      * ==================================================================
      * COPYBOOK : CERI01VB - AMER INLAND CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERI01VB.
           05  CERI-REC-TYPE        PIC X(2).
           05  CERI-CERTIFICATE-NO        PIC X(12).
           05  CERI-INLAND-REF            PIC X(10).
           05  CERI-TREATY-REF            PIC X(12).
           05  CERI-PORT-OF-DISCHARGE     PIC X(5).
           05  CERI-INSURED-NAME          PIC X(60).
           05  CERI-CURRENCY-CODE         PIC X(3).
           05  CERI-CREATED-BY            PIC X(12).
           05  CERI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CERI-PERIL-CODE            PIC X(4).
           05  CERI-FILLER          PIC X(39).
