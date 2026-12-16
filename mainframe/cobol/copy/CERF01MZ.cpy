      * ==================================================================
      * COPYBOOK : CERF01MZ - APAC FLEET CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERF01MZ.
           05  CERF-REC-TYPE        PIC X(2).
           05  CERF-CERTIFICATE-NO        PIC X(12).
           05  CERF-FLEET-REF             PIC X(10).
           05  CERF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CERF-VESSEL-NAME           PIC X(40).
           05  CERF-APPROVED-FLAG         PIC X.
           05  CERF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CERF-CURRENCY-CODE         PIC X(3).
           05  CERF-PERIL-CODE            PIC X(4).
           05  CERF-STATUS-CODE           PIC X(3).
           05  CERF-CREATED-BY            PIC X(12).
           05  CERF-QUANTITY              PIC S9(9) COMP.
           05  CERF-FILLER          PIC X(27).
