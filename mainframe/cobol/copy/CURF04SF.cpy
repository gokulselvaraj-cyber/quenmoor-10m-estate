      * ==================================================================
      * COPYBOOK : CURF04SF - LEVANT FLEET CURRENCY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CURF04SF.
           05  CURF-REC-TYPE        PIC X(2).
           05  CURF-CURRENCY-NO           PIC X(12).
           05  CURF-FLEET-REF             PIC X(12).
           05  CURF-COUNTRY-CODE          PIC X(2).
           05  CURF-CURRENCY-CODE         PIC X(3).
           05  CURF-PORT-OF-DISCHARGE     PIC X(5).
           05  CURF-CREATED-BY            PIC X(12).
           05  CURF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CURF-PRIORITY              PIC S9(9) COMP.
           05  CURF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CURF-FILLER          PIC X(31).
