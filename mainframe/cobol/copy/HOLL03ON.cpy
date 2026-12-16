      * ==================================================================
      * COPYBOOK : HOLL03ON - GULF LIABILITY HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLL03ON.
           05  HOLL-REC-TYPE        PIC X(2).
           05  HOLL-HOLD-NO               PIC X(12).
           05  HOLL-LIABILITY-REF         PIC X(16).
           05  HOLL-TREATY-REF            PIC X(12).
           05  HOLL-BROKER-REF            PIC X(14).
           05  HOLL-VOYAGE-REF            PIC X(16).
           05  HOLL-PORT-OF-LOADING       PIC X(5).
           05  HOLL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  HOLL-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  HOLL-PRIORITY              PIC S9(9) COMP.
           05  HOLL-LIEN-FLAG             PIC X.
           05  HOLL-FILLER          PIC X(39).
