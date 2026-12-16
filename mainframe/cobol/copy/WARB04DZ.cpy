      * ==================================================================
      * COPYBOOK : WARB04DZ - BALTIC BROKER WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARB04DZ.
           05  WARB-REC-TYPE        PIC X(2).
           05  WARB-WARRANTY-NO           PIC X(12).
           05  WARB-BROKER-REF            PIC X(16).
           05  WARB-CARGO-CLASS           PIC X(4).
           05  WARB-EXPIRY-DATE           PIC 9(8).
           05  WARB-EXPIRY-DATE-R REDEFINES WARB-EXPIRY-DATE.
               10  WARB-YYYY  PIC 9(4).
               10  WARB-MM    PIC 99.
               10  WARB-DD    PIC 99.
           05  WARB-CREATED-BY            PIC X(12).
           05  WARB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  WARB-LIEN-FLAG             PIC X.
           05  WARB-STATUS-CODE           PIC X(3).
           05  WARB-TREATY-REF            PIC X(12).
           05  WARB-VOYAGE-REF            PIC X(16).
           05  WARB-FILLER          PIC X(39).
