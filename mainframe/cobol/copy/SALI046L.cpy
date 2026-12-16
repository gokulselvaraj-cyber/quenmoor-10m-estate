      * ==================================================================
      * COPYBOOK : SALI046L - BALTIC INLAND SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALI046L.
           05  SALI-REC-TYPE        PIC X(2).
           05  SALI-SALVAGE-NO            PIC X(12).
           05  SALI-INLAND-REF            PIC X(10).
           05  SALI-TREATY-REF            PIC X(12).
           05  SALI-INSURED-NAME          PIC X(60).
           05  SALI-CREATED-TS            PIC X(26).
           05  SALI-LIEN-FLAG             PIC X.
           05  SALI-CONTACT-EMAIL         PIC X(80).
           05  SALI-CARGO-CLASS           PIC X(4).
           05  SALI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  SALI-PORT-OF-LOADING       PIC X(5).
           05  SALI-FILLER          PIC X(37).
