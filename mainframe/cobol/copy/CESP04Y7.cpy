      * ==================================================================
      * COPYBOOK : CESP04Y7 - LEVANT PROJECT CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESP04Y7.
           05  CESP-REC-TYPE        PIC X(2).
           05  CESP-CESSION-NO            PIC X(12).
           05  CESP-PROJECT-REF           PIC X(10).
           05  CESP-PORT-OF-LOADING       PIC X(5).
           05  CESP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CESP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CESP-BROKER-REF            PIC X(14).
           05  CESP-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESP-LIEN-FLAG             PIC X.
           05  CESP-VESSEL-NAME           PIC X(40).
           05  CESP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CESP-PERIL-CODE            PIC X(4).
           05  CESP-FILLER          PIC X(23).
