      * ==================================================================
      * COPYBOOK : VOYI041C - BALTIC INLAND VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYI041C.
           05  VOYI-REC-TYPE        PIC X(2).
           05  VOYI-VOYAGE-NO             PIC X(12).
           05  VOYI-INLAND-REF            PIC X(16).
           05  VOYI-APPROVED-FLAG         PIC X.
           05  VOYI-PORT-OF-LOADING       PIC X(5).
           05  VOYI-CARGO-CLASS           PIC X(4).
           05  VOYI-LINE-COUNT            PIC S9(9) COMP.
           05  VOYI-BROKER-REF            PIC X(14).
           05  VOYI-VESSEL-NAME           PIC X(40).
           05  VOYI-STATUS-CODE           PIC X(3).
           05  VOYI-CONTACT-EMAIL         PIC X(80).
           05  VOYI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  VOYI-QUANTITY              PIC S9(9) COMP.
           05  VOYI-EFFECTIVE-DATE        PIC 9(8).
           05  VOYI-EFFECTIVE-DATE-R REDEFINES VOYI-EFFECTIVE-DATE.
               10  VOYI-YYYY  PIC 9(4).
               10  VOYI-MM    PIC 99.
               10  VOYI-DD    PIC 99.
           05  VOYI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VOYI-FILLER          PIC X(16).
