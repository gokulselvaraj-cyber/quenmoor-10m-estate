      * ==================================================================
      * COPYBOOK : BORL0239 - AMER LIABILITY BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORL0239.
           05  BORL-REC-TYPE        PIC X(2).
           05  BORL-BORDEREAU-NO          PIC X(12).
           05  BORL-LIABILITY-REF         PIC X(12).
           05  BORL-VESSEL-NAME           PIC X(40).
           05  BORL-CANCELLED-FLAG        PIC X.
           05  BORL-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  BORL-PERIL-CODE            PIC X(4).
           05  BORL-APPROVED-FLAG         PIC X.
           05  BORL-PORT-OF-LOADING       PIC X(5).
           05  BORL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  BORL-INSURED-NAME          PIC X(60).
           05  BORL-VOYAGE-REF            PIC X(16).
           05  BORL-CREATED-TS            PIC X(26).
           05  BORL-BROKER-REF            PIC X(14).
           05  BORL-CREATED-BY            PIC X(12).
           05  BORL-FILLER          PIC X(37).
