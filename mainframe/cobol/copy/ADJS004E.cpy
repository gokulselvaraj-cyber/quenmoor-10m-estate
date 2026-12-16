      * ==================================================================
      * COPYBOOK : ADJS004E - STORAGE ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJS004E.
           05  ADJS-REC-TYPE        PIC X(2).
           05  ADJS-ADJUSTER-NO           PIC X(12).
           05  ADJS-STORAGE-REF           PIC X(12).
           05  ADJS-PORT-OF-LOADING       PIC X(5).
           05  ADJS-LIEN-FLAG             PIC X.
           05  ADJS-CARGO-CLASS           PIC X(4).
           05  ADJS-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ADJS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  ADJS-VESSEL-NAME           PIC X(40).
           05  ADJS-STATUS-CODE           PIC X(3).
           05  ADJS-VOYAGE-REF            PIC X(16).
           05  ADJS-REMARKS               PIC X(120).
           05  ADJS-COUNTRY-CODE          PIC X(2).
           05  ADJS-FILLER          PIC X(30).
