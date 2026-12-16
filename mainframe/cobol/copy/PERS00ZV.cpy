      * ==================================================================
      * COPYBOOK : PERS00ZV - EMEA STORAGE PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERS00ZV.
           05  PERS-REC-TYPE        PIC X(2).
           05  PERS-PERIL-NO              PIC X(12).
           05  PERS-STORAGE-REF           PIC X(16).
           05  PERS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PERS-CREATED-TS            PIC X(26).
           05  PERS-VESSEL-NAME           PIC X(40).
           05  PERS-SURVEYOR-REF          PIC X(12).
           05  PERS-EXPIRY-DATE           PIC 9(8).
           05  PERS-EXPIRY-DATE-R REDEFINES PERS-EXPIRY-DATE.
               10  PERS-YYYY  PIC 9(4).
               10  PERS-MM    PIC 99.
               10  PERS-DD    PIC 99.
           05  PERS-CANCELLED-FLAG        PIC X.
           05  PERS-STATUS-CODE           PIC X(3).
           05  PERS-FILLER          PIC X(35).
