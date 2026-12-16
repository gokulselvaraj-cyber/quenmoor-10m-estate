      * ==================================================================
      * COPYBOOK : TREO02D8 - NORDIC OFFSHORE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREO02D8.
           05  TREO-REC-TYPE        PIC X(2).
           05  TREO-TREATY-NO             PIC X(12).
           05  TREO-OFFSHORE-REF          PIC X(12).
           05  TREO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TREO-LIEN-FLAG             PIC X.
           05  TREO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TREO-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  TREO-CURRENCY-CODE         PIC X(3).
           05  TREO-INSURED-NAME          PIC X(60).
           05  TREO-UPDATED-TS            PIC X(26).
           05  TREO-TREATY-REF            PIC X(12).
           05  TREO-STATUS-CODE           PIC X(3).
           05  TREO-VOYAGE-REF            PIC X(16).
           05  TREO-FILLER          PIC X(36).
