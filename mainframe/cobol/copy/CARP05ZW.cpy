      * ==================================================================
      * COPYBOOK : CARP05ZW - APAC1PROJECT CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARP05ZW.
           05  CARP-REC-TYPE        PIC X(2).
           05  CARP-CARRIER-NO            PIC X(12).
           05  CARP-PROJECT-REF           PIC X(10).
           05  CARP-REMARKS               PIC X(120).
           05  CARP-UPDATED-TS            PIC X(26).
           05  CARP-CONTACT-EMAIL         PIC X(80).
           05  CARP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CARP-CANCELLED-FLAG        PIC X.
           05  CARP-STATUS-CODE           PIC X(3).
           05  CARP-CURRENCY-CODE         PIC X(3).
           05  CARP-PERIL-CODE            PIC X(4).
           05  CARP-FILLER          PIC X(36).
