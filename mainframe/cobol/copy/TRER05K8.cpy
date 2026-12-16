      * ==================================================================
      * COPYBOOK : TRER05K8 - APAC1REINSURANCE TREATY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  TRER05K8.
           05  TRER-REC-TYPE        PIC X(2).
           05  TRER-TREATY-NO             PIC X(12).
           05  TRER-REINSURANCE-REF       PIC X(16).
           05  TRER-QUANTITY              PIC S9(9) COMP.
           05  TRER-CONTAINER-COUNT       PIC S9(9) COMP.
           05  TRER-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  TRER-COUNTRY-CODE          PIC X(2).
           05  TRER-CARGO-CLASS           PIC X(4).
           05  TRER-CONTACT-EMAIL         PIC X(80).
           05  TRER-LIEN-FLAG             PIC X.
           05  TRER-CURRENCY-CODE         PIC X(3).
           05  TRER-CANCELLED-FLAG        PIC X.
           05  TRER-BROKER-REF            PIC X(14).
           05  TRER-FILLER          PIC X(24).
