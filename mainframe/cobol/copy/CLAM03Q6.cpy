      * ==================================================================
      * COPYBOOK : CLAM03Q6 - GULF MARINE CLAUSE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAM03Q6.
           05  CLAM-REC-TYPE        PIC X(2).
           05  CLAM-CLAUSE-NO             PIC X(12).
           05  CLAM-MARINE-REF            PIC X(16).
           05  CLAM-PORT-OF-DISCHARGE     PIC X(5).
           05  CLAM-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CLAM-CANCELLED-FLAG        PIC X.
           05  CLAM-APPROVED-FLAG         PIC X.
           05  CLAM-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CLAM-LIEN-FLAG             PIC X.
           05  CLAM-COUNTRY-CODE          PIC X(2).
           05  CLAM-BROKER-REF            PIC X(14).
           05  CLAM-VESSEL-NAME           PIC X(40).
           05  CLAM-PERIL-CODE            PIC X(4).
           05  CLAM-CONTACT-EMAIL         PIC X(80).
           05  CLAM-LINE-COUNT            PIC S9(9) COMP.
           05  CLAM-FILLER          PIC X(22).
