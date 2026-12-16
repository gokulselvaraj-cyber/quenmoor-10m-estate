      * ==================================================================
      * COPYBOOK : RATC01I4 - APAC CARGO RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATC01I4.
           05  RATC-REC-TYPE        PIC X(2).
           05  RATC-RATE-NO               PIC X(12).
           05  RATC-CARGO-REF             PIC X(10).
           05  RATC-UPDATED-TS            PIC X(26).
           05  RATC-STATUS-CODE           PIC X(3).
           05  RATC-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RATC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RATC-COUNTRY-CODE          PIC X(2).
           05  RATC-CONTACT-EMAIL         PIC X(80).
           05  RATC-QUANTITY              PIC S9(9) COMP.
           05  RATC-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  RATC-CURRENCY-CODE         PIC X(3).
           05  RATC-PORT-OF-LOADING       PIC X(5).
           05  RATC-LIEN-FLAG             PIC X.
           05  RATC-PORT-OF-DISCHARGE     PIC X(5).
           05  RATC-FILLER          PIC X(20).
