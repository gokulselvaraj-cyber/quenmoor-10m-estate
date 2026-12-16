      * ==================================================================
      * COPYBOOK : CESP02Q7 - NORDIC PROJECT CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESP02Q7.
           05  CESP-REC-TYPE        PIC X(2).
           05  CESP-CESSION-NO            PIC X(12).
           05  CESP-PROJECT-REF           PIC X(16).
           05  CESP-TREATY-REF            PIC X(12).
           05  CESP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CESP-STATUS-CODE           PIC X(3).
           05  CESP-CREATED-TS            PIC X(26).
           05  CESP-INSURED-NAME          PIC X(60).
           05  CESP-EXPIRY-DATE           PIC 9(8).
           05  CESP-EXPIRY-DATE-R REDEFINES CESP-EXPIRY-DATE.
               10  CESP-YYYY  PIC 9(4).
               10  CESP-MM    PIC 99.
               10  CESP-DD    PIC 99.
           05  CESP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CESP-PORT-OF-DISCHARGE     PIC X(5).
           05  CESP-LINE-COUNT            PIC S9(9) COMP.
           05  CESP-BROKER-REF            PIC X(14).
           05  CESP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CESP-LIEN-FLAG             PIC X.
           05  CESP-FILLER          PIC X(23).
