      * ==================================================================
      * COPYBOOK : AUDF054K - EMEA1FLEET AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDF054K.
           05  AUDF-REC-TYPE        PIC X(2).
           05  AUDF-AUDIT-NO              PIC X(12).
           05  AUDF-FLEET-REF             PIC X(12).
           05  AUDF-CANCELLED-FLAG        PIC X.
           05  AUDF-CREATED-TS            PIC X(26).
           05  AUDF-CURRENCY-CODE         PIC X(3).
           05  AUDF-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  AUDF-SURVEYOR-REF          PIC X(12).
           05  AUDF-EFFECTIVE-DATE        PIC 9(8).
           05  AUDF-EFFECTIVE-DATE-R REDEFINES AUDF-EFFECTIVE-DATE.
               10  AUDF-YYYY  PIC 9(4).
               10  AUDF-MM    PIC 99.
               10  AUDF-DD    PIC 99.
           05  AUDF-STATUS-CODE           PIC X(3).
           05  AUDF-VESSEL-NAME           PIC X(40).
           05  AUDF-PORT-OF-LOADING       PIC X(5).
           05  AUDF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  AUDF-VOYAGE-REF            PIC X(16).
           05  AUDF-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDF-FILLER          PIC X(36).
