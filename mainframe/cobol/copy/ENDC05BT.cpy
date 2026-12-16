      * ==================================================================
      * COPYBOOK : ENDC05BT - EMEA1CARGO ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDC05BT.
           05  ENDC-REC-TYPE        PIC X(2).
           05  ENDC-ENDORSEMENT-NO        PIC X(12).
           05  ENDC-CARGO-REF             PIC X(16).
           05  ENDC-CANCELLED-FLAG        PIC X.
           05  ENDC-APPROVED-FLAG         PIC X.
           05  ENDC-BROKER-REF            PIC X(14).
           05  ENDC-VOYAGE-REF            PIC X(16).
           05  ENDC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ENDC-LIEN-FLAG             PIC X.
           05  ENDC-CREATED-BY            PIC X(12).
           05  ENDC-CONTACT-EMAIL         PIC X(80).
           05  ENDC-PORT-OF-DISCHARGE     PIC X(5).
           05  ENDC-FILLER          PIC X(33).
