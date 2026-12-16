      * ==================================================================
      * COPYBOOK : INCS0561 - EMEA1STORAGE INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCS0561.
           05  INCS-REC-TYPE        PIC X(2).
           05  INCS-INCIDENT-NO           PIC X(12).
           05  INCS-STORAGE-REF           PIC X(10).
           05  INCS-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCS-CREATED-TS            PIC X(26).
           05  INCS-SURVEYOR-REF          PIC X(12).
           05  INCS-QUANTITY              PIC S9(9) COMP.
           05  INCS-PORT-OF-LOADING       PIC X(5).
           05  INCS-CARGO-CLASS           PIC X(4).
           05  INCS-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  INCS-PORT-OF-DISCHARGE     PIC X(5).
           05  INCS-VOYAGE-REF            PIC X(16).
           05  INCS-EFFECTIVE-DATE        PIC 9(8).
           05  INCS-EFFECTIVE-DATE-R REDEFINES INCS-EFFECTIVE-DATE.
               10  INCS-YYYY  PIC 9(4).
               10  INCS-MM    PIC 99.
               10  INCS-DD    PIC 99.
           05  INCS-FILLER          PIC X(17).
