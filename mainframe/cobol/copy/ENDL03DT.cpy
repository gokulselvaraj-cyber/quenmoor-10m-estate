      * ==================================================================
      * COPYBOOK : ENDL03DT - GULF LIABILITY ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDL03DT.
           05  ENDL-REC-TYPE        PIC X(2).
           05  ENDL-ENDORSEMENT-NO        PIC X(12).
           05  ENDL-LIABILITY-REF         PIC X(12).
           05  ENDL-EXPIRY-DATE           PIC 9(8).
           05  ENDL-EXPIRY-DATE-R REDEFINES ENDL-EXPIRY-DATE.
               10  ENDL-YYYY  PIC 9(4).
               10  ENDL-MM    PIC 99.
               10  ENDL-DD    PIC 99.
           05  ENDL-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  ENDL-CANCELLED-FLAG        PIC X.
           05  ENDL-TREATY-REF            PIC X(12).
           05  ENDL-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDL-LIEN-FLAG             PIC X.
           05  ENDL-COUNTRY-CODE          PIC X(2).
           05  ENDL-STATUS-CODE           PIC X(3).
           05  ENDL-UPDATED-TS            PIC X(26).
           05  ENDL-FILLER          PIC X(33).
