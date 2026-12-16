      * ==================================================================
      * COPYBOOK : HOLF027B - AMER FLEET HOLD RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  HOLF027B.
           05  HOLF-REC-TYPE        PIC X(2).
           05  HOLF-HOLD-NO               PIC X(12).
           05  HOLF-FLEET-REF             PIC X(12).
           05  HOLF-CARGO-CLASS           PIC X(4).
           05  HOLF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  HOLF-LINE-COUNT            PIC S9(9) COMP.
           05  HOLF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  HOLF-VOYAGE-REF            PIC X(16).
           05  HOLF-STATUS-CODE           PIC X(3).
           05  HOLF-EXPIRY-DATE           PIC 9(8).
           05  HOLF-EXPIRY-DATE-R REDEFINES HOLF-EXPIRY-DATE.
               10  HOLF-YYYY  PIC 9(4).
               10  HOLF-MM    PIC 99.
               10  HOLF-DD    PIC 99.
           05  HOLF-EFFECTIVE-DATE        PIC 9(8).
           05  HOLF-EFFECTIVE-DATE-R REDEFINES HOLF-EFFECTIVE-DATE.
               10  HOLF-YYYY  PIC 9(4).
               10  HOLF-MM    PIC 99.
               10  HOLF-DD    PIC 99.
           05  HOLF-QUANTITY              PIC S9(9) COMP.
           05  HOLF-FILLER          PIC X(39).
