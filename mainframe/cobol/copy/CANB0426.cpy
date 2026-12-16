      * ==================================================================
      * COPYBOOK : CANB0426 - BALTIC BROKER CANCELLATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CANB0426.
           05  CANB-REC-TYPE        PIC X(2).
           05  CANB-CANCELLATION-NO       PIC X(12).
           05  CANB-BROKER-REF            PIC X(10).
           05  CANB-SURVEYOR-REF          PIC X(12).
           05  CANB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CANB-CARGO-CLASS           PIC X(4).
           05  CANB-VOYAGE-REF            PIC X(16).
           05  CANB-VESSEL-NAME           PIC X(40).
           05  CANB-CANCELLED-FLAG        PIC X.
           05  CANB-LIEN-FLAG             PIC X.
           05  CANB-CONTACT-EMAIL         PIC X(80).
           05  CANB-SETTLEMENT-DATE       PIC 9(8).
           05  CANB-SETTLEMENT-DATE-R REDEFINES CANB-SETTLEMENT-DATE.
               10  CANB-YYYY  PIC 9(4).
               10  CANB-MM    PIC 99.
               10  CANB-DD    PIC 99.
           05  CANB-PORT-OF-LOADING       PIC X(5).
           05  CANB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CANB-FILLER          PIC X(22).
