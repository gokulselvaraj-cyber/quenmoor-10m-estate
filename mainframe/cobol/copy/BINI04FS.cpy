      * ==================================================================
      * COPYBOOK : BINI04FS - BALTIC INLAND BINDER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BINI04FS.
           05  BINI-REC-TYPE        PIC X(2).
           05  BINI-BINDER-NO             PIC X(12).
           05  BINI-INLAND-REF            PIC X(12).
           05  BINI-EXPIRY-DATE           PIC 9(8).
           05  BINI-EXPIRY-DATE-R REDEFINES BINI-EXPIRY-DATE.
               10  BINI-YYYY  PIC 9(4).
               10  BINI-MM    PIC 99.
               10  BINI-DD    PIC 99.
           05  BINI-VESSEL-NAME           PIC X(40).
           05  BINI-QUANTITY              PIC S9(9) COMP.
           05  BINI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BINI-CARGO-CLASS           PIC X(4).
           05  BINI-PORT-OF-LOADING       PIC X(5).
           05  BINI-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  BINI-STATUS-CODE           PIC X(3).
           05  BINI-CANCELLED-FLAG        PIC X.
           05  BINI-INSURED-NAME          PIC X(60).
           05  BINI-TREATY-REF            PIC X(12).
           05  BINI-VOYAGE-REF            PIC X(16).
           05  BINI-FILLER          PIC X(32).
