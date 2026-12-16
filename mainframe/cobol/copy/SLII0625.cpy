      * ==================================================================
      * COPYBOOK : SLII0625 - APAC1INLAND SLIP RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SLII0625.
           05  SLII-REC-TYPE        PIC X(2).
           05  SLII-SLIP-NO               PIC X(12).
           05  SLII-INLAND-REF            PIC X(16).
           05  SLII-PORT-OF-DISCHARGE     PIC X(5).
           05  SLII-STATUS-CODE           PIC X(3).
           05  SLII-REMARKS               PIC X(120).
           05  SLII-BROKER-REF            PIC X(14).
           05  SLII-QUANTITY              PIC S9(9) COMP.
           05  SLII-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SLII-PERIL-CODE            PIC X(4).
           05  SLII-CREATED-BY            PIC X(12).
           05  SLII-FILLER          PIC X(21).
