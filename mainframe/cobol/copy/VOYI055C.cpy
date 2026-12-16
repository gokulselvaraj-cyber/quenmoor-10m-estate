      * ==================================================================
      * COPYBOOK : VOYI055C - EMEA1INLAND VOYAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  VOYI055C.
           05  VOYI-REC-TYPE        PIC X(2).
           05  VOYI-VOYAGE-NO             PIC X(12).
           05  VOYI-INLAND-REF            PIC X(16).
           05  VOYI-PRIORITY              PIC S9(9) COMP.
           05  VOYI-UPDATED-TS            PIC X(26).
           05  VOYI-CREATED-TS            PIC X(26).
           05  VOYI-VOYAGE-REF            PIC X(16).
           05  VOYI-CANCELLED-FLAG        PIC X.
           05  VOYI-EXPIRY-DATE           PIC 9(8).
           05  VOYI-EXPIRY-DATE-R REDEFINES VOYI-EXPIRY-DATE.
               10  VOYI-YYYY  PIC 9(4).
               10  VOYI-MM    PIC 99.
               10  VOYI-DD    PIC 99.
           05  VOYI-REMARKS               PIC X(120).
           05  VOYI-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  VOYI-FILLER          PIC X(16).
