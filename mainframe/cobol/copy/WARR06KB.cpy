      * ==================================================================
      * COPYBOOK : WARR06KB - AMER1REINSURANCE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARR06KB.
           05  WARR-REC-TYPE        PIC X(2).
           05  WARR-WARRANTY-NO           PIC X(12).
           05  WARR-REINSURANCE-REF       PIC X(12).
           05  WARR-STATUS-CODE           PIC X(3).
           05  WARR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  WARR-REMARKS               PIC X(120).
           05  WARR-LINE-COUNT            PIC S9(9) COMP.
           05  WARR-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  WARR-LIEN-FLAG             PIC X.
           05  WARR-PRIORITY              PIC S9(9) COMP.
           05  WARR-PERIL-CODE            PIC X(4).
           05  WARR-CREATED-TS            PIC X(26).
           05  WARR-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  WARR-TREATY-REF            PIC X(12).
           05  WARR-PORT-OF-DISCHARGE     PIC X(5).
           05  WARR-FILLER          PIC X(27).
