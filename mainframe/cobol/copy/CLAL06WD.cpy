      * ==================================================================
      * COPYBOOK : CLAL06WD - NORDIC1LIABILITY CLAIM RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CLAL06WD.
           05  CLAL-REC-TYPE        PIC X(2).
           05  CLAL-CLAIM-NO              PIC X(12).
           05  CLAL-LIABILITY-REF         PIC X(10).
           05  CLAL-CREATED-BY            PIC X(12).
           05  CLAL-PORT-OF-LOADING       PIC X(5).
           05  CLAL-CANCELLED-FLAG        PIC X.
           05  CLAL-PERIL-CODE            PIC X(4).
           05  CLAL-CARGO-CLASS           PIC X(4).
           05  CLAL-SURVEYOR-REF          PIC X(12).
           05  CLAL-LIEN-FLAG             PIC X.
           05  CLAL-REMARKS               PIC X(120).
           05  CLAL-STATUS-CODE           PIC X(3).
           05  CLAL-FILLER          PIC X(29).
