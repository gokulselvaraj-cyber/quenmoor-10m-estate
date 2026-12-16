      * ==================================================================
      * COPYBOOK : ACCO04IY - LEVANT OFFSHORE ACCUMULATION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ACCO04IY.
           05  ACCO-REC-TYPE        PIC X(2).
           05  ACCO-ACCUMULATION-NO       PIC X(12).
           05  ACCO-OFFSHORE-REF          PIC X(12).
           05  ACCO-QUANTITY              PIC S9(9) COMP.
           05  ACCO-EXPIRY-DATE           PIC 9(8).
           05  ACCO-EXPIRY-DATE-R REDEFINES ACCO-EXPIRY-DATE.
               10  ACCO-YYYY  PIC 9(4).
               10  ACCO-MM    PIC 99.
               10  ACCO-DD    PIC 99.
           05  ACCO-REMARKS               PIC X(120).
           05  ACCO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ACCO-LIEN-FLAG             PIC X.
           05  ACCO-EFFECTIVE-DATE        PIC 9(8).
           05  ACCO-EFFECTIVE-DATE-R REDEFINES ACCO-EFFECTIVE-DATE.
               10  ACCO-YYYY  PIC 9(4).
               10  ACCO-MM    PIC 99.
               10  ACCO-DD    PIC 99.
           05  ACCO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  ACCO-SURVEYOR-REF          PIC X(12).
           05  ACCO-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ACCO-STATUS-CODE           PIC X(3).
           05  ACCO-FILLER          PIC X(26).
