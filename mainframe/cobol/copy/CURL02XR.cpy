      * ==================================================================
      * COPYBOOK : CURL02XR - IBERIA LIABILITY CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURL02XR.
           05  CURL-REC-TYPE        PIC X(2).
           05  CURL-CURRENCY-NO           PIC X(12).
           05  CURL-LIABILITY-REF         PIC X(16).
           05  CURL-PRIORITY              PIC S9(9) COMP.
           05  CURL-BROKER-REF            PIC X(14).
           05  CURL-INSURED-NAME          PIC X(60).
           05  CURL-SURVEYOR-REF          PIC X(12).
           05  CURL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CURL-CURRENCY-CODE         PIC X(3).
           05  CURL-LIEN-FLAG             PIC X.
           05  CURL-PORT-OF-LOADING       PIC X(5).
           05  CURL-STATUS-CODE           PIC X(3).
           05  CURL-QUANTITY              PIC S9(9) COMP.
           05  CURL-CREATED-TS            PIC X(26).
           05  CURL-FILLER          PIC X(31).
