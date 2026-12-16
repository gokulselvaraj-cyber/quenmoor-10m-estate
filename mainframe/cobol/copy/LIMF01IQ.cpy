      * ==================================================================
      * COPYBOOK : LIMF01IQ - APAC FLEET LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMF01IQ.
           05  LIMF-REC-TYPE        PIC X(2).
           05  LIMF-LIMIT-NO              PIC X(12).
           05  LIMF-FLEET-REF             PIC X(10).
           05  LIMF-QUANTITY              PIC S9(9) COMP.
           05  LIMF-PORT-OF-LOADING       PIC X(5).
           05  LIMF-CREATED-BY            PIC X(12).
           05  LIMF-PERIL-CODE            PIC X(4).
           05  LIMF-BROKER-REF            PIC X(14).
           05  LIMF-LIEN-FLAG             PIC X.
           05  LIMF-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMF-VESSEL-NAME           PIC X(40).
           05  LIMF-FILLER          PIC X(18).
