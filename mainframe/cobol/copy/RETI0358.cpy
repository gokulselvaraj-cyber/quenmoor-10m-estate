      * ==================================================================
      * COPYBOOK : RETI0358 - IBERIA INLAND RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETI0358.
           05  RETI-REC-TYPE        PIC X(2).
           05  RETI-RETROCESSION-NO       PIC X(12).
           05  RETI-INLAND-REF            PIC X(16).
           05  RETI-PORT-OF-DISCHARGE     PIC X(5).
           05  RETI-BROKER-REF            PIC X(14).
           05  RETI-COUNTRY-CODE          PIC X(2).
           05  RETI-UPDATED-TS            PIC X(26).
           05  RETI-STATUS-CODE           PIC X(3).
           05  RETI-VOYAGE-REF            PIC X(16).
           05  RETI-LINE-COUNT            PIC S9(9) COMP.
           05  RETI-PERIL-CODE            PIC X(4).
           05  RETI-CREATED-TS            PIC X(26).
           05  RETI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RETI-APPROVED-FLAG         PIC X.
           05  RETI-FILLER          PIC X(36).
