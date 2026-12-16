      * ==================================================================
      * COPYBOOK : LINL001I - LIABILITY LINESLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LINL001I.
           05  LINL-REC-TYPE        PIC X(2).
           05  LINL-LINESLIP-NO           PIC X(12).
           05  LINL-LIABILITY-REF         PIC X(10).
           05  LINL-INSURED-NAME          PIC X(60).
           05  LINL-STATUS-CODE           PIC X(3).
           05  LINL-COUNTRY-CODE          PIC X(2).
           05  LINL-PERIL-CODE            PIC X(4).
           05  LINL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LINL-CARGO-CLASS           PIC X(4).
           05  LINL-PORT-OF-LOADING       PIC X(5).
           05  LINL-FILLER          PIC X(22).
