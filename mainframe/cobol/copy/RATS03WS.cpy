      * ==================================================================
      * COPYBOOK : RATS03WS - BALTIC STORAGE RATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RATS03WS.
           05  RATS-REC-TYPE        PIC X(2).
           05  RATS-RATE-NO               PIC X(12).
           05  RATS-STORAGE-REF           PIC X(16).
           05  RATS-CONTACT-EMAIL         PIC X(80).
           05  RATS-PRIORITY              PIC S9(9) COMP.
           05  RATS-COUNTRY-CODE          PIC X(2).
           05  RATS-EXPIRY-DATE           PIC 9(8).
           05  RATS-EXPIRY-DATE-R REDEFINES RATS-EXPIRY-DATE.
               10  RATS-YYYY  PIC 9(4).
               10  RATS-MM    PIC 99.
               10  RATS-DD    PIC 99.
           05  RATS-VESSEL-NAME           PIC X(40).
           05  RATS-PORT-OF-DISCHARGE     PIC X(5).
           05  RATS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  RATS-PORT-OF-LOADING       PIC X(5).
           05  RATS-FILLER          PIC X(20).
