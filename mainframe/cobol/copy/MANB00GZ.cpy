      * ==================================================================
      * COPYBOOK : MANB00GZ - BROKER MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANB00GZ.
           05  MANB-REC-TYPE        PIC X(2).
           05  MANB-MANIFEST-NO           PIC X(12).
           05  MANB-BROKER-REF            PIC X(12).
           05  MANB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  MANB-VOYAGE-REF            PIC X(16).
           05  MANB-CANCELLED-FLAG        PIC X.
           05  MANB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  MANB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANB-PERIL-CODE            PIC X(4).
           05  MANB-LIEN-FLAG             PIC X.
           05  MANB-CONTACT-EMAIL         PIC X(80).
           05  MANB-PORT-OF-LOADING       PIC X(5).
           05  MANB-FILLER          PIC X(27).
