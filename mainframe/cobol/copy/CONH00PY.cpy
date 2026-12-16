      * ==================================================================
      * COPYBOOK : CONH00PY - EMEA HULL CONTAINER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CONH00PY.
           05  CONH-REC-TYPE        PIC X(2).
           05  CONH-CONTAINER-NO          PIC X(12).
           05  CONH-HULL-REF              PIC X(10).
           05  CONH-EFFECTIVE-DATE        PIC 9(8).
           05  CONH-EFFECTIVE-DATE-R REDEFINES CONH-EFFECTIVE-DATE.
               10  CONH-YYYY  PIC 9(4).
               10  CONH-MM    PIC 99.
               10  CONH-DD    PIC 99.
           05  CONH-PORT-OF-LOADING       PIC X(5).
           05  CONH-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CONH-CONTACT-EMAIL         PIC X(80).
           05  CONH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CONH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CONH-CARGO-CLASS           PIC X(4).
           05  CONH-BROKER-REF            PIC X(14).
           05  CONH-REMARKS               PIC X(120).
           05  CONH-FILLER          PIC X(38).
