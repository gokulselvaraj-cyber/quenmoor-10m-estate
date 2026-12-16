      * ==================================================================
      * COPYBOOK : SURI08AS - GULF1INLAND SURVEYOR RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SURI08AS.
           05  SURI-REC-TYPE        PIC X(2).
           05  SURI-SURVEYOR-NO           PIC X(12).
           05  SURI-INLAND-REF            PIC X(12).
           05  SURI-EXPIRY-DATE           PIC 9(8).
           05  SURI-EXPIRY-DATE-R REDEFINES SURI-EXPIRY-DATE.
               10  SURI-YYYY  PIC 9(4).
               10  SURI-MM    PIC 99.
               10  SURI-DD    PIC 99.
           05  SURI-CREATED-TS            PIC X(26).
           05  SURI-LIEN-FLAG             PIC X.
           05  SURI-CARGO-CLASS           PIC X(4).
           05  SURI-BROKER-REF            PIC X(14).
           05  SURI-VOYAGE-REF            PIC X(16).
           05  SURI-STATUS-CODE           PIC X(3).
           05  SURI-SURVEYOR-REF          PIC X(12).
           05  SURI-PORT-OF-DISCHARGE     PIC X(5).
           05  SURI-UPDATED-TS            PIC X(26).
           05  SURI-FILLER          PIC X(20).
