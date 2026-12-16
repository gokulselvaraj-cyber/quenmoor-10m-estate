      * ==================================================================
      * COPYBOOK : ENDB01UT - AMER BROKER ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDB01UT.
           05  ENDB-REC-TYPE        PIC X(2).
           05  ENDB-ENDORSEMENT-NO        PIC X(12).
           05  ENDB-BROKER-REF            PIC X(16).
           05  ENDB-COUNTRY-CODE          PIC X(2).
           05  ENDB-VOYAGE-REF            PIC X(16).
           05  ENDB-UPDATED-TS            PIC X(26).
           05  ENDB-CONTACT-EMAIL         PIC X(80).
           05  ENDB-CANCELLED-FLAG        PIC X.
           05  ENDB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDB-PORT-OF-LOADING       PIC X(5).
           05  ENDB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  ENDB-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ENDB-VESSEL-NAME           PIC X(40).
           05  ENDB-EXPIRY-DATE           PIC 9(8).
           05  ENDB-EXPIRY-DATE-R REDEFINES ENDB-EXPIRY-DATE.
               10  ENDB-YYYY  PIC 9(4).
               10  ENDB-MM    PIC 99.
               10  ENDB-DD    PIC 99.
           05  ENDB-FILLER          PIC X(21).
