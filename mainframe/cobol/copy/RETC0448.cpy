      * ==================================================================
      * COPYBOOK : RETC0448 - BALTIC CARGO RETROCESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RETC0448.
           05  RETC-REC-TYPE        PIC X(2).
           05  RETC-RETROCESSION-NO       PIC X(12).
           05  RETC-CARGO-REF             PIC X(16).
           05  RETC-QUANTITY              PIC S9(9) COMP.
           05  RETC-VESSEL-NAME           PIC X(40).
           05  RETC-CONTACT-EMAIL         PIC X(80).
           05  RETC-CANCELLED-FLAG        PIC X.
           05  RETC-PORT-OF-DISCHARGE     PIC X(5).
           05  RETC-SURVEYOR-REF          PIC X(12).
           05  RETC-LIEN-FLAG             PIC X.
           05  RETC-CREATED-TS            PIC X(26).
           05  RETC-APPROVED-FLAG         PIC X.
           05  RETC-FILLER          PIC X(24).
