      * ==================================================================
      * COPYBOOK : CARO04LW - LEVANT OFFSHORE CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARO04LW.
           05  CARO-REC-TYPE        PIC X(2).
           05  CARO-CARRIER-NO            PIC X(12).
           05  CARO-OFFSHORE-REF          PIC X(12).
           05  CARO-SURVEYOR-REF          PIC X(12).
           05  CARO-PORT-OF-LOADING       PIC X(5).
           05  CARO-REMARKS               PIC X(120).
           05  CARO-CANCELLED-FLAG        PIC X.
           05  CARO-EXPIRY-DATE           PIC 9(8).
           05  CARO-EXPIRY-DATE-R REDEFINES CARO-EXPIRY-DATE.
               10  CARO-YYYY  PIC 9(4).
               10  CARO-MM    PIC 99.
               10  CARO-DD    PIC 99.
           05  CARO-TREATY-REF            PIC X(12).
           05  CARO-VESSEL-NAME           PIC X(40).
           05  CARO-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CARO-FILLER          PIC X(36).
