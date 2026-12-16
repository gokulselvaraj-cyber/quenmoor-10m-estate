      * ==================================================================
      * COPYBOOK : BINO05X4 - APAC1OFFSHORE BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINO05X4.
           05  BINO-REC-TYPE        PIC X(2).
           05  BINO-BINDER-NO             PIC X(12).
           05  BINO-OFFSHORE-REF          PIC X(12).
           05  BINO-PORT-OF-DISCHARGE     PIC X(5).
           05  BINO-CARGO-CLASS           PIC X(4).
           05  BINO-STATUS-CODE           PIC X(3).
           05  BINO-PRIORITY              PIC S9(9) COMP.
           05  BINO-PERIL-CODE            PIC X(4).
           05  BINO-LINE-COUNT            PIC S9(9) COMP.
           05  BINO-VOYAGE-REF            PIC X(16).
           05  BINO-BROKER-REF            PIC X(14).
           05  BINO-FILLER          PIC X(32).
