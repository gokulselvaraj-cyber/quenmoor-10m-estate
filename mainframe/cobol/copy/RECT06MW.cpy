      * ==================================================================
      * COPYBOOK : RECT06MW - AMER1TRANSIT RECOVERY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RECT06MW.
           05  RECT-REC-TYPE        PIC X(2).
           05  RECT-RECOVERY-NO           PIC X(12).
           05  RECT-TRANSIT-REF           PIC X(12).
           05  RECT-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RECT-REMARKS               PIC X(120).
           05  RECT-PORT-OF-DISCHARGE     PIC X(5).
           05  RECT-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  RECT-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  RECT-CARGO-CLASS           PIC X(4).
           05  RECT-TREATY-REF            PIC X(12).
           05  RECT-CREATED-BY            PIC X(12).
           05  RECT-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  RECT-LIEN-FLAG             PIC X.
           05  RECT-FILLER          PIC X(24).
