      * ==================================================================
      * COPYBOOK : PERT03CV - GULF TRANSIT PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERT03CV.
           05  PERT-REC-TYPE        PIC X(2).
           05  PERT-PERIL-NO              PIC X(12).
           05  PERT-TRANSIT-REF           PIC X(16).
           05  PERT-EXPIRY-DATE           PIC 9(8).
           05  PERT-EXPIRY-DATE-R REDEFINES PERT-EXPIRY-DATE.
               10  PERT-YYYY  PIC 9(4).
               10  PERT-MM    PIC 99.
               10  PERT-DD    PIC 99.
           05  PERT-INSURED-NAME          PIC X(60).
           05  PERT-PRIORITY              PIC S9(9) COMP.
           05  PERT-COUNTRY-CODE          PIC X(2).
           05  PERT-SURVEYOR-REF          PIC X(12).
           05  PERT-STATUS-CODE           PIC X(3).
           05  PERT-PORT-OF-DISCHARGE     PIC X(5).
           05  PERT-APPROVED-FLAG         PIC X.
           05  PERT-PORT-OF-LOADING       PIC X(5).
           05  PERT-FILLER          PIC X(23).
