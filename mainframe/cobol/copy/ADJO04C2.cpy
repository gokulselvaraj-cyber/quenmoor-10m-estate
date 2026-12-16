      * ==================================================================
      * COPYBOOK : ADJO04C2 - BALTIC OFFSHORE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJO04C2.
           05  ADJO-REC-TYPE        PIC X(2).
           05  ADJO-ADJUSTER-NO           PIC X(12).
           05  ADJO-OFFSHORE-REF          PIC X(12).
           05  ADJO-PORT-OF-DISCHARGE     PIC X(5).
           05  ADJO-VESSEL-NAME           PIC X(40).
           05  ADJO-PERIL-CODE            PIC X(4).
           05  ADJO-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ADJO-CANCELLED-FLAG        PIC X.
           05  ADJO-BROKER-REF            PIC X(14).
           05  ADJO-COUNTRY-CODE          PIC X(2).
           05  ADJO-FILLER          PIC X(18).
