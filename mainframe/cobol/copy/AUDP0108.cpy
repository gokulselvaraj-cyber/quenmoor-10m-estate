      * ==================================================================
      * COPYBOOK : AUDP0108 - EMEA PROJECT AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDP0108.
           05  AUDP-REC-TYPE        PIC X(2).
           05  AUDP-AUDIT-NO              PIC X(12).
           05  AUDP-PROJECT-REF           PIC X(16).
           05  AUDP-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDP-STATUS-CODE           PIC X(3).
           05  AUDP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  AUDP-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  AUDP-QUANTITY              PIC S9(9) COMP.
           05  AUDP-PORT-OF-LOADING       PIC X(5).
           05  AUDP-TREATY-REF            PIC X(12).
           05  AUDP-EXPIRY-DATE           PIC 9(8).
           05  AUDP-EXPIRY-DATE-R REDEFINES AUDP-EXPIRY-DATE.
               10  AUDP-YYYY  PIC 9(4).
               10  AUDP-MM    PIC 99.
               10  AUDP-DD    PIC 99.
           05  AUDP-VOYAGE-REF            PIC X(16).
           05  AUDP-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  AUDP-SETTLEMENT-DATE       PIC 9(8).
           05  AUDP-SETTLEMENT-DATE-R REDEFINES AUDP-SETTLEMENT-DATE.
               10  AUDP-YYYY  PIC 9(4).
               10  AUDP-MM    PIC 99.
               10  AUDP-DD    PIC 99.
           05  AUDP-CREATED-TS            PIC X(26).
           05  AUDP-FILLER          PIC X(24).
