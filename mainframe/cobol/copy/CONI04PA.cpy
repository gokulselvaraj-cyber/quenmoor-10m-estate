      * ==================================================================
      * COPYBOOK : CONI04PA - LEVANT INLAND CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONI04PA.
           05  CONI-REC-TYPE        PIC X(2).
           05  CONI-CONTAINER-NO          PIC X(12).
           05  CONI-INLAND-REF            PIC X(10).
           05  CONI-UPDATED-TS            PIC X(26).
           05  CONI-CARGO-CLASS           PIC X(4).
           05  CONI-CREATED-TS            PIC X(26).
           05  CONI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CONI-STATUS-CODE           PIC X(3).
           05  CONI-VOYAGE-REF            PIC X(16).
           05  CONI-INSURED-NAME          PIC X(60).
           05  CONI-FILLER          PIC X(38).
