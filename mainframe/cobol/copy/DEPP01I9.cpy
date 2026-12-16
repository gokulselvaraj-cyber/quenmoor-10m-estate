      * ==================================================================
      * COPYBOOK : DEPP01I9 - APAC PROJECT DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPP01I9.
           05  DEPP-REC-TYPE        PIC X(2).
           05  DEPP-DEPOT-NO              PIC X(12).
           05  DEPP-PROJECT-REF           PIC X(10).
           05  DEPP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEPP-CONTACT-EMAIL         PIC X(80).
           05  DEPP-PRIORITY              PIC S9(9) COMP.
           05  DEPP-STATUS-CODE           PIC X(3).
           05  DEPP-BROKER-REF            PIC X(14).
           05  DEPP-PERIL-CODE            PIC X(4).
           05  DEPP-CURRENCY-CODE         PIC X(3).
           05  DEPP-CREATED-TS            PIC X(26).
           05  DEPP-INSURED-NAME          PIC X(60).
           05  DEPP-FILLER          PIC X(25).
