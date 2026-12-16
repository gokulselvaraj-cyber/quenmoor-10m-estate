      * ==================================================================
      * COPYBOOK : EXCS02B3 - NORDIC STORAGE EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCS02B3.
           05  EXCS-REC-TYPE        PIC X(2).
           05  EXCS-EXCESS-NO             PIC X(12).
           05  EXCS-STORAGE-REF           PIC X(10).
           05  EXCS-EXPIRY-DATE           PIC 9(8).
           05  EXCS-EXPIRY-DATE-R REDEFINES EXCS-EXPIRY-DATE.
               10  EXCS-YYYY  PIC 9(4).
               10  EXCS-MM    PIC 99.
               10  EXCS-DD    PIC 99.
           05  EXCS-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  EXCS-VESSEL-NAME           PIC X(40).
           05  EXCS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  EXCS-LIEN-FLAG             PIC X.
           05  EXCS-REMARKS               PIC X(120).
           05  EXCS-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  EXCS-QUANTITY              PIC S9(9) COMP.
           05  EXCS-STATUS-CODE           PIC X(3).
           05  EXCS-BROKER-REF            PIC X(14).
           05  EXCS-FILLER          PIC X(31).
