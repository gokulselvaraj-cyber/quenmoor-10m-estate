      * ==================================================================
      * COPYBOOK : RETL03U8 - GULF LIABILITY RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETL03U8.
           05  RETL-REC-TYPE        PIC X(2).
           05  RETL-RETROCESSION-NO       PIC X(12).
           05  RETL-LIABILITY-REF         PIC X(16).
           05  RETL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RETL-LIEN-FLAG             PIC X.
           05  RETL-UPDATED-TS            PIC X(26).
           05  RETL-CANCELLED-FLAG        PIC X.
           05  RETL-QUANTITY              PIC S9(9) COMP.
           05  RETL-VOYAGE-REF            PIC X(16).
           05  RETL-CREATED-BY            PIC X(12).
           05  RETL-VESSEL-NAME           PIC X(40).
           05  RETL-FILLER          PIC X(24).
