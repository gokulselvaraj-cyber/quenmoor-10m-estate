      * ==================================================================
      * COPYBOOK : ENDC047T - BALTIC CARGO ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDC047T.
           05  ENDC-REC-TYPE        PIC X(2).
           05  ENDC-ENDORSEMENT-NO        PIC X(12).
           05  ENDC-CARGO-REF             PIC X(10).
           05  ENDC-CONTACT-EMAIL         PIC X(80).
           05  ENDC-TREATY-REF            PIC X(12).
           05  ENDC-QUANTITY              PIC S9(9) COMP.
           05  ENDC-VOYAGE-REF            PIC X(16).
           05  ENDC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDC-COUNTRY-CODE          PIC X(2).
           05  ENDC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ENDC-BROKER-REF            PIC X(14).
           05  ENDC-FILLER          PIC X(33).
