      * ==================================================================
      * COPYBOOK : CERR05ZN - APAC1REINSURANCE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERR05ZN.
           05  CERR-REC-TYPE        PIC X(2).
           05  CERR-CERTIFICATE-NO        PIC X(12).
           05  CERR-REINSURANCE-REF       PIC X(16).
           05  CERR-PERIL-CODE            PIC X(4).
           05  CERR-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CERR-PORT-OF-DISCHARGE     PIC X(5).
           05  CERR-CONTACT-EMAIL         PIC X(80).
           05  CERR-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CERR-LINE-COUNT            PIC S9(9) COMP.
           05  CERR-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CERR-PORT-OF-LOADING       PIC X(5).
           05  CERR-PRIORITY              PIC S9(9) COMP.
           05  CERR-LIEN-FLAG             PIC X.
           05  CERR-TREATY-REF            PIC X(12).
           05  CERR-STATUS-CODE           PIC X(3).
           05  CERR-FILLER          PIC X(27).
