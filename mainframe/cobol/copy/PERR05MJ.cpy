      * ==================================================================
      * COPYBOOK : PERR05MJ - APAC1REINSURANCE PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERR05MJ.
           05  PERR-REC-TYPE        PIC X(2).
           05  PERR-PERIL-NO              PIC X(12).
           05  PERR-REINSURANCE-REF       PIC X(16).
           05  PERR-CURRENCY-CODE         PIC X(3).
           05  PERR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERR-PORT-OF-LOADING       PIC X(5).
           05  PERR-APPROVED-FLAG         PIC X.
           05  PERR-STATUS-CODE           PIC X(3).
           05  PERR-PERIL-CODE            PIC X(4).
           05  PERR-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  PERR-VESSEL-NAME           PIC X(40).
           05  PERR-CREATED-BY            PIC X(12).
           05  PERR-FILLER          PIC X(35).
