      * ==================================================================
      * COPYBOOK : INSO048S - BALTIC OFFSHORE INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSO048S.
           05  INSO-REC-TYPE        PIC X(2).
           05  INSO-INSTALMENT-NO         PIC X(12).
           05  INSO-OFFSHORE-REF          PIC X(16).
           05  INSO-EXPIRY-DATE           PIC 9(8).
           05  INSO-EXPIRY-DATE-R REDEFINES INSO-EXPIRY-DATE.
               10  INSO-YYYY  PIC 9(4).
               10  INSO-MM    PIC 99.
               10  INSO-DD    PIC 99.
           05  INSO-TREATY-REF            PIC X(12).
           05  INSO-SURVEYOR-REF          PIC X(12).
           05  INSO-BROKER-REF            PIC X(14).
           05  INSO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  INSO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INSO-LIEN-FLAG             PIC X.
           05  INSO-APPROVED-FLAG         PIC X.
           05  INSO-EFFECTIVE-DATE        PIC 9(8).
           05  INSO-EFFECTIVE-DATE-R REDEFINES INSO-EFFECTIVE-DATE.
               10  INSO-YYYY  PIC 9(4).
               10  INSO-MM    PIC 99.
               10  INSO-DD    PIC 99.
           05  INSO-STATUS-CODE           PIC X(3).
           05  INSO-CARGO-CLASS           PIC X(4).
           05  INSO-FILLER          PIC X(20).
