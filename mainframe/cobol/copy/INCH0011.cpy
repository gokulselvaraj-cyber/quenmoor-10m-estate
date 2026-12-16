      * ==================================================================
      * COPYBOOK : INCH0011 - HULL INCIDENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INCH0011.
           05  INCH-REC-TYPE        PIC X(2).
           05  INCH-INCIDENT-NO           PIC X(12).
           05  INCH-HULL-REF              PIC X(12).
           05  INCH-CARGO-CLASS           PIC X(4).
           05  INCH-CREATED-BY            PIC X(12).
           05  INCH-TREATY-REF            PIC X(12).
           05  INCH-PRIORITY              PIC S9(9) COMP.
           05  INCH-CANCELLED-FLAG        PIC X.
           05  INCH-CREATED-TS            PIC X(26).
           05  INCH-PERIL-CODE            PIC X(4).
           05  INCH-UPDATED-TS            PIC X(26).
           05  INCH-REMARKS               PIC X(120).
           05  INCH-FILLER          PIC X(29).
