      * ==================================================================
      * COPYBOOK : ROUO05JC - EMEA1OFFSHORE ROUTE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ROUO05JC.
           05  ROUO-REC-TYPE        PIC X(2).
           05  ROUO-ROUTE-NO              PIC X(12).
           05  ROUO-OFFSHORE-REF          PIC X(16).
           05  ROUO-REMARKS               PIC X(120).
           05  ROUO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  ROUO-VESSEL-NAME           PIC X(40).
           05  ROUO-TREATY-REF            PIC X(12).
           05  ROUO-PERIL-CODE            PIC X(4).
           05  ROUO-STATUS-CODE           PIC X(3).
           05  ROUO-EFFECTIVE-DATE        PIC 9(8).
           05  ROUO-EFFECTIVE-DATE-R REDEFINES ROUO-EFFECTIVE-DATE.
               10  ROUO-YYYY  PIC 9(4).
               10  ROUO-MM    PIC 99.
               10  ROUO-DD    PIC 99.
           05  ROUO-QUANTITY              PIC S9(9) COMP.
           05  ROUO-UPDATED-TS            PIC X(26).
           05  ROUO-FILLER          PIC X(16).
