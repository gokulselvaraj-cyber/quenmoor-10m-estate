      * ==================================================================
      * COPYBOOK : CERI07ZB - GULF1INLAND CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERI07ZB.
           05  CERI-REC-TYPE        PIC X(2).
           05  CERI-CERTIFICATE-NO        PIC X(12).
           05  CERI-INLAND-REF            PIC X(16).
           05  CERI-STATUS-CODE           PIC X(3).
           05  CERI-INSURED-NAME          PIC X(60).
           05  CERI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CERI-BROKER-REF            PIC X(14).
           05  CERI-VOYAGE-REF            PIC X(16).
           05  CERI-PORT-OF-LOADING       PIC X(5).
           05  CERI-VESSEL-NAME           PIC X(40).
           05  CERI-CANCELLED-FLAG        PIC X.
           05  CERI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CERI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CERI-PERIL-CODE            PIC X(4).
           05  CERI-FILLER          PIC X(39).
