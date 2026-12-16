      * ==================================================================
      * COPYBOOK : RECL04X8 - LEVANT LIABILITY RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECL04X8.
           05  RECL-REC-TYPE        PIC X(2).
           05  RECL-RECOVERY-NO           PIC X(12).
           05  RECL-LIABILITY-REF         PIC X(10).
           05  RECL-PORT-OF-LOADING       PIC X(5).
           05  RECL-UPDATED-TS            PIC X(26).
           05  RECL-CARGO-CLASS           PIC X(4).
           05  RECL-CURRENCY-CODE         PIC X(3).
           05  RECL-TREATY-REF            PIC X(12).
           05  RECL-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RECL-INSURED-NAME          PIC X(60).
           05  RECL-LINE-COUNT            PIC S9(9) COMP.
           05  RECL-QUANTITY              PIC S9(9) COMP.
           05  RECL-CREATED-TS            PIC X(26).
           05  RECL-BROKER-REF            PIC X(14).
           05  RECL-CONTACT-EMAIL         PIC X(80).
           05  RECL-FILLER          PIC X(36).
