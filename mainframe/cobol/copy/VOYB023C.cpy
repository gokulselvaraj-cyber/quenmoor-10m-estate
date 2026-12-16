      * ==================================================================
      * COPYBOOK : VOYB023C - AMER BROKER VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYB023C.
           05  VOYB-REC-TYPE        PIC X(2).
           05  VOYB-VOYAGE-NO             PIC X(12).
           05  VOYB-BROKER-REF            PIC X(12).
           05  VOYB-STATUS-CODE           PIC X(3).
           05  VOYB-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  VOYB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  VOYB-CARGO-CLASS           PIC X(4).
           05  VOYB-EXPIRY-DATE           PIC 9(8).
           05  VOYB-EXPIRY-DATE-R REDEFINES VOYB-EXPIRY-DATE.
               10  VOYB-YYYY  PIC 9(4).
               10  VOYB-MM    PIC 99.
               10  VOYB-DD    PIC 99.
           05  VOYB-REMARKS               PIC X(120).
           05  VOYB-PORT-OF-LOADING       PIC X(5).
           05  VOYB-EFFECTIVE-DATE        PIC 9(8).
           05  VOYB-EFFECTIVE-DATE-R REDEFINES VOYB-EFFECTIVE-DATE.
               10  VOYB-YYYY  PIC 9(4).
               10  VOYB-MM    PIC 99.
               10  VOYB-DD    PIC 99.
           05  VOYB-FILLER          PIC X(16).
