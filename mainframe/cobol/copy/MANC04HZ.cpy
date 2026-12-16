      * ==================================================================
      * COPYBOOK : MANC04HZ - LEVANT CARGO MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANC04HZ.
           05  MANC-REC-TYPE        PIC X(2).
           05  MANC-MANIFEST-NO           PIC X(12).
           05  MANC-CARGO-REF             PIC X(16).
           05  MANC-VESSEL-NAME           PIC X(40).
           05  MANC-REMARKS               PIC X(120).
           05  MANC-PERIL-CODE            PIC X(4).
           05  MANC-LIEN-FLAG             PIC X.
           05  MANC-PORT-OF-LOADING       PIC X(5).
           05  MANC-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  MANC-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANC-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANC-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  MANC-FILLER          PIC X(39).
