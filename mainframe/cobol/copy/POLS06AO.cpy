      * ==================================================================
      * COPYBOOK : POLS06AO - AMER1STORAGE POLICY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  POLS06AO.
           05  POLS-REC-TYPE        PIC X(2).
           05  POLS-POLICY-NO             PIC X(12).
           05  POLS-STORAGE-REF           PIC X(10).
           05  POLS-PORT-OF-LOADING       PIC X(5).
           05  POLS-TREATY-REF            PIC X(12).
           05  POLS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  POLS-LIEN-FLAG             PIC X.
           05  POLS-LINE-COUNT            PIC S9(9) COMP.
           05  POLS-CARGO-CLASS           PIC X(4).
           05  POLS-EXPIRY-DATE           PIC 9(8).
           05  POLS-EXPIRY-DATE-R REDEFINES POLS-EXPIRY-DATE.
               10  POLS-YYYY  PIC 9(4).
               10  POLS-MM    PIC 99.
               10  POLS-DD    PIC 99.
           05  POLS-PRIORITY              PIC S9(9) COMP.
           05  POLS-CONTACT-EMAIL         PIC X(80).
           05  POLS-VESSEL-NAME           PIC X(40).
           05  POLS-FILLER          PIC X(16).
