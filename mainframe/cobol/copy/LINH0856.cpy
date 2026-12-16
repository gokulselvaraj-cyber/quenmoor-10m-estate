      * ==================================================================
      * COPYBOOK : LINH0856 - GULF1HULL LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINH0856.
           05  LINH-REC-TYPE        PIC X(2).
           05  LINH-LINESLIP-NO           PIC X(12).
           05  LINH-HULL-REF              PIC X(16).
           05  LINH-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINH-CARGO-CLASS           PIC X(4).
           05  LINH-PORT-OF-LOADING       PIC X(5).
           05  LINH-APPROVED-FLAG         PIC X.
           05  LINH-TREATY-REF            PIC X(12).
           05  LINH-CREATED-BY            PIC X(12).
           05  LINH-LIEN-FLAG             PIC X.
           05  LINH-PERIL-CODE            PIC X(4).
           05  LINH-BROKER-REF            PIC X(14).
           05  LINH-COUNTRY-CODE          PIC X(2).
           05  LINH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  LINH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LINH-FILLER          PIC X(34).
