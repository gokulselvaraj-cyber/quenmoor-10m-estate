      * ==================================================================
      * COPYBOOK : SALP021X - AMER PROJECT SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALP021X.
           05  SALP-REC-TYPE        PIC X(2).
           05  SALP-SALVAGE-NO            PIC X(12).
           05  SALP-PROJECT-REF           PIC X(10).
           05  SALP-LIEN-FLAG             PIC X.
           05  SALP-STATUS-CODE           PIC X(3).
           05  SALP-EFFECTIVE-DATE        PIC 9(8).
           05  SALP-EFFECTIVE-DATE-R REDEFINES SALP-EFFECTIVE-DATE.
               10  SALP-YYYY  PIC 9(4).
               10  SALP-MM    PIC 99.
               10  SALP-DD    PIC 99.
           05  SALP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SALP-CANCELLED-FLAG        PIC X.
           05  SALP-PORT-OF-DISCHARGE     PIC X(5).
           05  SALP-EXPIRY-DATE           PIC 9(8).
           05  SALP-EXPIRY-DATE-R REDEFINES SALP-EXPIRY-DATE.
               10  SALP-YYYY  PIC 9(4).
               10  SALP-MM    PIC 99.
               10  SALP-DD    PIC 99.
           05  SALP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  SALP-TREATY-REF            PIC X(12).
           05  SALP-BROKER-REF            PIC X(14).
           05  SALP-SURVEYOR-REF          PIC X(12).
           05  SALP-FILLER          PIC X(37).
