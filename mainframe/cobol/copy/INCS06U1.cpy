      * ==================================================================
      * COPYBOOK : INCS06U1 - NORDIC1STORAGE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCS06U1.
           05  INCS-REC-TYPE        PIC X(2).
           05  INCS-INCIDENT-NO           PIC X(12).
           05  INCS-STORAGE-REF           PIC X(16).
           05  INCS-QUANTITY              PIC S9(9) COMP.
           05  INCS-COUNTRY-CODE          PIC X(2).
           05  INCS-CARGO-CLASS           PIC X(4).
           05  INCS-TREATY-REF            PIC X(12).
           05  INCS-VESSEL-NAME           PIC X(40).
           05  INCS-CONTACT-EMAIL         PIC X(80).
           05  INCS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  INCS-LINE-COUNT            PIC S9(9) COMP.
           05  INCS-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INCS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INCS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  INCS-FILLER          PIC X(17).
