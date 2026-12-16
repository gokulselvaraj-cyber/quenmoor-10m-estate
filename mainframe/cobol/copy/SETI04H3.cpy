      * ==================================================================
      * COPYBOOK : SETI04H3 - LEVANT INLAND SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETI04H3.
           05  SETI-REC-TYPE        PIC X(2).
           05  SETI-SETTLEMENT-NO         PIC X(12).
           05  SETI-INLAND-REF            PIC X(12).
           05  SETI-PORT-OF-DISCHARGE     PIC X(5).
           05  SETI-PERIL-CODE            PIC X(4).
           05  SETI-BROKER-REF            PIC X(14).
           05  SETI-CREATED-BY            PIC X(12).
           05  SETI-QUANTITY              PIC S9(9) COMP.
           05  SETI-REMARKS               PIC X(120).
           05  SETI-CONTACT-EMAIL         PIC X(80).
           05  SETI-FILLER          PIC X(31).
