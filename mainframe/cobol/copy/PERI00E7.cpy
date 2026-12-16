      * ==================================================================
      * COPYBOOK : PERI00E7 - INLAND PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERI00E7.
           05  PERI-REC-TYPE        PIC X(2).
           05  PERI-PERIL-NO              PIC X(12).
           05  PERI-INLAND-REF            PIC X(16).
           05  PERI-EXPIRY-DATE           PIC 9(8).
           05  PERI-EXPIRY-DATE-R REDEFINES PERI-EXPIRY-DATE.
               10  PERI-YYYY  PIC 9(4).
               10  PERI-MM    PIC 99.
               10  PERI-DD    PIC 99.
           05  PERI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  PERI-VESSEL-NAME           PIC X(40).
           05  PERI-CARGO-CLASS           PIC X(4).
           05  PERI-QUANTITY              PIC S9(9) COMP.
           05  PERI-SURVEYOR-REF          PIC X(12).
           05  PERI-EFFECTIVE-DATE        PIC 9(8).
           05  PERI-EFFECTIVE-DATE-R REDEFINES PERI-EFFECTIVE-DATE.
               10  PERI-YYYY  PIC 9(4).
               10  PERI-MM    PIC 99.
               10  PERI-DD    PIC 99.
           05  PERI-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  PERI-FILLER          PIC X(23).
