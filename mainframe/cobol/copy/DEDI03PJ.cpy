      * ==================================================================
      * COPYBOOK : DEDI03PJ - GULF INLAND DEDUCTIBLE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  DEDI03PJ.
           05  DEDI-REC-TYPE        PIC X(2).
           05  DEDI-DEDUCTIBLE-NO         PIC X(12).
           05  DEDI-INLAND-REF            PIC X(12).
           05  DEDI-PERIL-CODE            PIC X(4).
           05  DEDI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  DEDI-VOYAGE-REF            PIC X(16).
           05  DEDI-SURVEYOR-REF          PIC X(12).
           05  DEDI-PORT-OF-LOADING       PIC X(5).
           05  DEDI-REMARKS               PIC X(120).
           05  DEDI-EFFECTIVE-DATE        PIC 9(8).
           05  DEDI-EFFECTIVE-DATE-R REDEFINES DEDI-EFFECTIVE-DATE.
               10  DEDI-YYYY  PIC 9(4).
               10  DEDI-MM    PIC 99.
               10  DEDI-DD    PIC 99.
           05  DEDI-BROKER-REF            PIC X(14).
           05  DEDI-INSURED-NAME          PIC X(60).
           05  DEDI-FILLER          PIC X(23).
