      * ==================================================================
      * COPYBOOK : EXCT0303 - IBERIA TRANSIT EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCT0303.
           05  EXCT-REC-TYPE        PIC X(2).
           05  EXCT-EXCESS-NO             PIC X(12).
           05  EXCT-TRANSIT-REF           PIC X(10).
           05  EXCT-CONTACT-EMAIL         PIC X(80).
           05  EXCT-SETTLEMENT-DATE       PIC 9(8).
           05  EXCT-SETTLEMENT-DATE-R REDEFINES EXCT-SETTLEMENT-DATE.
               10  EXCT-YYYY  PIC 9(4).
               10  EXCT-MM    PIC 99.
               10  EXCT-DD    PIC 99.
           05  EXCT-BROKER-REF            PIC X(14).
           05  EXCT-EFFECTIVE-DATE        PIC 9(8).
           05  EXCT-EFFECTIVE-DATE-R REDEFINES EXCT-EFFECTIVE-DATE.
               10  EXCT-YYYY  PIC 9(4).
               10  EXCT-MM    PIC 99.
               10  EXCT-DD    PIC 99.
           05  EXCT-PORT-OF-LOADING       PIC X(5).
           05  EXCT-LIEN-FLAG             PIC X.
           05  EXCT-CARGO-CLASS           PIC X(4).
           05  EXCT-VESSEL-NAME           PIC X(40).
           05  EXCT-REMARKS               PIC X(120).
           05  EXCT-STATUS-CODE           PIC X(3).
           05  EXCT-VOYAGE-REF            PIC X(16).
           05  EXCT-FILLER          PIC X(19).
