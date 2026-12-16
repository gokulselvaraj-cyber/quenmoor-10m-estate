      * ==================================================================
      * COPYBOOK : INSI00KF - EMEA INLAND INSURED RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSI00KF.
           05  INSI-REC-TYPE        PIC X(2).
           05  INSI-INSURED-NO            PIC X(12).
           05  INSI-INLAND-REF            PIC X(16).
           05  INSI-PORT-OF-DISCHARGE     PIC X(5).
           05  INSI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  INSI-EFFECTIVE-DATE        PIC 9(8).
           05  INSI-EFFECTIVE-DATE-R REDEFINES INSI-EFFECTIVE-DATE.
               10  INSI-YYYY  PIC 9(4).
               10  INSI-MM    PIC 99.
               10  INSI-DD    PIC 99.
           05  INSI-COUNTRY-CODE          PIC X(2).
           05  INSI-EXPIRY-DATE           PIC 9(8).
           05  INSI-EXPIRY-DATE-R REDEFINES INSI-EXPIRY-DATE.
               10  INSI-YYYY  PIC 9(4).
               10  INSI-MM    PIC 99.
               10  INSI-DD    PIC 99.
           05  INSI-CARGO-CLASS           PIC X(4).
           05  INSI-PORT-OF-LOADING       PIC X(5).
           05  INSI-INSURED-NAME          PIC X(60).
           05  INSI-FILLER          PIC X(31).
