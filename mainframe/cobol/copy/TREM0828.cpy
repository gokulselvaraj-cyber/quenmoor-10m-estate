      * ==================================================================
      * COPYBOOK : TREM0828 - GULF1MARINE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TREM0828.
           05  TREM-REC-TYPE        PIC X(2).
           05  TREM-TREATY-NO             PIC X(12).
           05  TREM-MARINE-REF            PIC X(10).
           05  TREM-CONTACT-EMAIL         PIC X(80).
           05  TREM-CANCELLED-FLAG        PIC X.
           05  TREM-CREATED-TS            PIC X(26).
           05  TREM-LIEN-FLAG             PIC X.
           05  TREM-PORT-OF-LOADING       PIC X(5).
           05  TREM-CARGO-CLASS           PIC X(4).
           05  TREM-BROKER-REF            PIC X(14).
           05  TREM-APPROVED-FLAG         PIC X.
           05  TREM-FILLER          PIC X(24).
