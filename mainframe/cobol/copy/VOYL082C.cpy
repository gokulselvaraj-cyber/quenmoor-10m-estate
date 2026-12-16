      * ==================================================================
      * COPYBOOK : VOYL082C - GULF1LIABILITY VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYL082C.
           05  VOYL-REC-TYPE        PIC X(2).
           05  VOYL-VOYAGE-NO             PIC X(12).
           05  VOYL-LIABILITY-REF         PIC X(12).
           05  VOYL-PERIL-CODE            PIC X(4).
           05  VOYL-BROKER-REF            PIC X(14).
           05  VOYL-PORT-OF-LOADING       PIC X(5).
           05  VOYL-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VOYL-CANCELLED-FLAG        PIC X.
           05  VOYL-CONTACT-EMAIL         PIC X(80).
           05  VOYL-CURRENCY-CODE         PIC X(3).
           05  VOYL-EFFECTIVE-DATE        PIC 9(8).
           05  VOYL-EFFECTIVE-DATE-R REDEFINES VOYL-EFFECTIVE-DATE.
               10  VOYL-YYYY  PIC 9(4).
               10  VOYL-MM    PIC 99.
               10  VOYL-DD    PIC 99.
           05  VOYL-INSURED-NAME          PIC X(60).
           05  VOYL-FILLER          PIC X(28).
