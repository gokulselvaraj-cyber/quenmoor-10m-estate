      * ==================================================================
      * COPYBOOK : DEPP04A9 - BALTIC PROJECT DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPP04A9.
           05  DEPP-REC-TYPE        PIC X(2).
           05  DEPP-DEPOT-NO              PIC X(12).
           05  DEPP-PROJECT-REF           PIC X(10).
           05  DEPP-TREATY-REF            PIC X(12).
           05  DEPP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  DEPP-QUANTITY              PIC S9(9) COMP.
           05  DEPP-PRIORITY              PIC S9(9) COMP.
           05  DEPP-COUNTRY-CODE          PIC X(2).
           05  DEPP-CREATED-BY            PIC X(12).
           05  DEPP-APPROVED-FLAG         PIC X.
           05  DEPP-PORT-OF-DISCHARGE     PIC X(5).
           05  DEPP-STATUS-CODE           PIC X(3).
           05  DEPP-FILLER          PIC X(25).
