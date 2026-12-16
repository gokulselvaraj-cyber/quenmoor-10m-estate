      * ==================================================================
      * COPYBOOK : RETM03NK - GULF MARINE RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETM03NK.
           05  RETM-REC-TYPE        PIC X(2).
           05  RETM-RETROCESSION-NO       PIC X(12).
           05  RETM-MARINE-REF            PIC X(10).
           05  RETM-BROKER-REF            PIC X(14).
           05  RETM-PORT-OF-LOADING       PIC X(5).
           05  RETM-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RETM-LINE-COUNT            PIC S9(9) COMP.
           05  RETM-PERIL-CODE            PIC X(4).
           05  RETM-STATUS-CODE           PIC X(3).
           05  RETM-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RETM-CREATED-TS            PIC X(26).
           05  RETM-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  RETM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RETM-CANCELLED-FLAG        PIC X.
           05  RETM-FILLER          PIC X(24).
