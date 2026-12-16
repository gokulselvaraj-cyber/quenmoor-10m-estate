      * ==================================================================
      * COPYBOOK : PERO01BJ - APAC OFFSHORE PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERO01BJ.
           05  PERO-REC-TYPE        PIC X(2).
           05  PERO-PERIL-NO              PIC X(12).
           05  PERO-OFFSHORE-REF          PIC X(12).
           05  PERO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERO-SURVEYOR-REF          PIC X(12).
           05  PERO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  PERO-PORT-OF-LOADING       PIC X(5).
           05  PERO-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERO-INSURED-NAME          PIC X(60).
           05  PERO-BROKER-REF            PIC X(14).
           05  PERO-PRIORITY              PIC S9(9) COMP.
           05  PERO-PORT-OF-DISCHARGE     PIC X(5).
           05  PERO-COUNTRY-CODE          PIC X(2).
           05  PERO-FILLER          PIC X(23).
