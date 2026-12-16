      * ==================================================================
      * COPYBOOK : DOCP07H0 - IBERIA1PROJECT DOCUMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DOCP07H0.
           05  DOCP-REC-TYPE        PIC X(2).
           05  DOCP-DOCUMENT-NO           PIC X(12).
           05  DOCP-PROJECT-REF           PIC X(12).
           05  DOCP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DOCP-PRIORITY              PIC S9(9) COMP.
           05  DOCP-LINE-COUNT            PIC S9(9) COMP.
           05  DOCP-CREATED-BY            PIC X(12).
           05  DOCP-QUANTITY              PIC S9(9) COMP.
           05  DOCP-COUNTRY-CODE          PIC X(2).
           05  DOCP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DOCP-PORT-OF-LOADING       PIC X(5).
           05  DOCP-TREATY-REF            PIC X(12).
           05  DOCP-APPROVED-FLAG         PIC X.
           05  DOCP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DOCP-FILLER          PIC X(28).
