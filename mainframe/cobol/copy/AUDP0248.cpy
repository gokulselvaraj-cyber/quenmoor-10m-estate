      * ==================================================================
      * COPYBOOK : AUDP0248 - AMER PROJECT AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDP0248.
           05  AUDP-REC-TYPE        PIC X(2).
           05  AUDP-AUDIT-NO              PIC X(12).
           05  AUDP-PROJECT-REF           PIC X(12).
           05  AUDP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  AUDP-LIEN-FLAG             PIC X.
           05  AUDP-CONTACT-EMAIL         PIC X(80).
           05  AUDP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDP-QUANTITY              PIC S9(9) COMP.
           05  AUDP-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  AUDP-SURVEYOR-REF          PIC X(12).
           05  AUDP-PERIL-CODE            PIC X(4).
           05  AUDP-PORT-OF-DISCHARGE     PIC X(5).
           05  AUDP-VESSEL-NAME           PIC X(40).
           05  AUDP-CARGO-CLASS           PIC X(4).
           05  AUDP-PORT-OF-LOADING       PIC X(5).
           05  AUDP-FILLER          PIC X(24).
