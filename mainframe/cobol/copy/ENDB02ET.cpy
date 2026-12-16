      * ==================================================================
      * COPYBOOK : ENDB02ET - NORDIC BROKER ENDORSEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ENDB02ET.
           05  ENDB-REC-TYPE        PIC X(2).
           05  ENDB-ENDORSEMENT-NO        PIC X(12).
           05  ENDB-BROKER-REF            PIC X(10).
           05  ENDB-PERIL-CODE            PIC X(4).
           05  ENDB-COUNTRY-CODE          PIC X(2).
           05  ENDB-APPROVED-FLAG         PIC X.
           05  ENDB-EXPIRY-DATE           PIC 9(8).
           05  ENDB-EXPIRY-DATE-R REDEFINES ENDB-EXPIRY-DATE.
               10  ENDB-YYYY  PIC 9(4).
               10  ENDB-MM    PIC 99.
               10  ENDB-DD    PIC 99.
           05  ENDB-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  ENDB-INSURED-NAME          PIC X(60).
           05  ENDB-UPDATED-TS            PIC X(26).
           05  ENDB-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ENDB-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  ENDB-STATUS-CODE           PIC X(3).
           05  ENDB-FILLER          PIC X(21).
