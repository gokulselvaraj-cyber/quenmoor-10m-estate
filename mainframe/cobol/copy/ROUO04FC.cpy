      * ==================================================================
      * COPYBOOK : ROUO04FC - BALTIC OFFSHORE ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUO04FC.
           05  ROUO-REC-TYPE        PIC X(2).
           05  ROUO-ROUTE-NO              PIC X(12).
           05  ROUO-OFFSHORE-REF          PIC X(10).
           05  ROUO-PORT-OF-LOADING       PIC X(5).
           05  ROUO-CONTACT-EMAIL         PIC X(80).
           05  ROUO-CARGO-CLASS           PIC X(4).
           05  ROUO-TREATY-REF            PIC X(12).
           05  ROUO-PRIORITY              PIC S9(9) COMP.
           05  ROUO-STATUS-CODE           PIC X(3).
           05  ROUO-APPROVED-FLAG         PIC X.
           05  ROUO-INSURED-NAME          PIC X(60).
           05  ROUO-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ROUO-VOYAGE-REF            PIC X(16).
           05  ROUO-COUNTRY-CODE          PIC X(2).
           05  ROUO-FILLER          PIC X(16).
