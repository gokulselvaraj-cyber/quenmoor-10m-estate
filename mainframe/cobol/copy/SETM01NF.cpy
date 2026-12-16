      * ==================================================================
      * COPYBOOK : SETM01NF - APAC MARINE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETM01NF.
           05  SETM-REC-TYPE        PIC X(2).
           05  SETM-SETTLEMENT-NO         PIC X(12).
           05  SETM-MARINE-REF            PIC X(16).
           05  SETM-BROKER-REF            PIC X(14).
           05  SETM-QUANTITY              PIC S9(9) COMP.
           05  SETM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SETM-STATUS-CODE           PIC X(3).
           05  SETM-UPDATED-TS            PIC X(26).
           05  SETM-PORT-OF-LOADING       PIC X(5).
           05  SETM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  SETM-FILLER          PIC X(19).
