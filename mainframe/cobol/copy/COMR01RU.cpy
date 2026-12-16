      * ==================================================================
      * COPYBOOK : COMR01RU - AMER REINSURANCE COMMISSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  COMR01RU.
           05  COMR-REC-TYPE        PIC X(2).
           05  COMR-COMMISSION-NO         PIC X(12).
           05  COMR-REINSURANCE-REF       PIC X(10).
           05  COMR-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  COMR-PRIORITY              PIC S9(9) COMP.
           05  COMR-PORT-OF-DISCHARGE     PIC X(5).
           05  COMR-REMARKS               PIC X(120).
           05  COMR-TREATY-REF            PIC X(12).
           05  COMR-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  COMR-PERIL-CODE            PIC X(4).
           05  COMR-APPROVED-FLAG         PIC X.
           05  COMR-LINE-COUNT            PIC S9(9) COMP.
           05  COMR-FILLER          PIC X(34).
