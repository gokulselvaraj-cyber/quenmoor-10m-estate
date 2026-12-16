      * ==================================================================
      * COPYBOOK : DEPI04QX - LEVANT INLAND DEPOT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEPI04QX.
           05  DEPI-REC-TYPE        PIC X(2).
           05  DEPI-DEPOT-NO              PIC X(12).
           05  DEPI-INLAND-REF            PIC X(10).
           05  DEPI-PORT-OF-DISCHARGE     PIC X(5).
           05  DEPI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  DEPI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  DEPI-INSURED-NAME          PIC X(60).
           05  DEPI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  DEPI-COUNTRY-CODE          PIC X(2).
           05  DEPI-CARGO-CLASS           PIC X(4).
           05  DEPI-STATUS-CODE           PIC X(3).
           05  DEPI-EXPIRY-DATE           PIC 9(8).
           05  DEPI-EXPIRY-DATE-R REDEFINES DEPI-EXPIRY-DATE.
               10  DEPI-YYYY  PIC 9(4).
               10  DEPI-MM    PIC 99.
               10  DEPI-DD    PIC 99.
           05  DEPI-PRIORITY              PIC S9(9) COMP.
           05  DEPI-CANCELLED-FLAG        PIC X.
           05  DEPI-FILLER          PIC X(25).
