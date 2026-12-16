      * ==================================================================
      * COPYBOOK : PERH046V - BALTIC HULL PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERH046V.
           05  PERH-REC-TYPE        PIC X(2).
           05  PERH-PERIL-NO              PIC X(12).
           05  PERH-HULL-REF              PIC X(12).
           05  PERH-STATUS-CODE           PIC X(3).
           05  PERH-COUNTRY-CODE          PIC X(2).
           05  PERH-BROKER-REF            PIC X(14).
           05  PERH-APPROVED-FLAG         PIC X.
           05  PERH-PERIL-CODE            PIC X(4).
           05  PERH-UPDATED-TS            PIC X(26).
           05  PERH-PORT-OF-DISCHARGE     PIC X(5).
           05  PERH-FILLER          PIC X(23).
