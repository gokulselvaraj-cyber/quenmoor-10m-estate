      * ==================================================================
      * COPYBOOK : SHIL021M - AMER LIABILITY SHIPMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SHIL021M.
           05  SHIL-REC-TYPE        PIC X(2).
           05  SHIL-SHIPMENT-NO           PIC X(12).
           05  SHIL-LIABILITY-REF         PIC X(10).
           05  SHIL-TREATY-REF            PIC X(12).
           05  SHIL-COUNTRY-CODE          PIC X(2).
           05  SHIL-VOYAGE-REF            PIC X(16).
           05  SHIL-APPROVED-FLAG         PIC X.
           05  SHIL-CREATED-TS            PIC X(26).
           05  SHIL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SHIL-PERIL-CODE            PIC X(4).
           05  SHIL-PRIORITY              PIC S9(9) COMP.
           05  SHIL-LINE-COUNT            PIC S9(9) COMP.
           05  SHIL-FILLER          PIC X(26).
