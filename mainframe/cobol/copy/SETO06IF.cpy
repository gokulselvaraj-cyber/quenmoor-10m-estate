      * ==================================================================
      * COPYBOOK : SETO06IF - AMER1OFFSHORE SETTLEMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SETO06IF.
           05  SETO-REC-TYPE        PIC X(2).
           05  SETO-SETTLEMENT-NO         PIC X(12).
           05  SETO-OFFSHORE-REF          PIC X(16).
           05  SETO-REMARKS               PIC X(120).
           05  SETO-CARGO-CLASS           PIC X(4).
           05  SETO-UPDATED-TS            PIC X(26).
           05  SETO-LINE-COUNT            PIC S9(9) COMP.
           05  SETO-LIEN-FLAG             PIC X.
           05  SETO-COUNTRY-CODE          PIC X(2).
           05  SETO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  SETO-SURVEYOR-REF          PIC X(12).
           05  SETO-FILLER          PIC X(31).
