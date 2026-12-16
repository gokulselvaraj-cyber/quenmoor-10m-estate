      * ==================================================================
      * COPYBOOK : CANP013I - EMEA PROJECT CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANP013I.
           05  CANP-REC-TYPE        PIC X(2).
           05  CANP-CANCELLATION-NO       PIC X(12).
           05  CANP-PROJECT-REF           PIC X(12).
           05  CANP-CARGO-CLASS           PIC X(4).
           05  CANP-LIEN-FLAG             PIC X.
           05  CANP-CREATED-BY            PIC X(12).
           05  CANP-APPROVED-FLAG         PIC X.
           05  CANP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CANP-SURVEYOR-REF          PIC X(12).
           05  CANP-SETTLEMENT-DATE       PIC 9(8).
           05  CANP-SETTLEMENT-DATE-R REDEFINES CANP-SETTLEMENT-DATE.
               10  CANP-YYYY  PIC 9(4).
               10  CANP-MM    PIC 99.
               10  CANP-DD    PIC 99.
           05  CANP-PORT-OF-DISCHARGE     PIC X(5).
           05  CANP-TREATY-REF            PIC X(12).
           05  CANP-COUNTRY-CODE          PIC X(2).
           05  CANP-FILLER          PIC X(22).
