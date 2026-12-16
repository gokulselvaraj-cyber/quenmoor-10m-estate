      * ==================================================================
      * COPYBOOK : SALH01B9 - APAC HULL SALVAGE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  SALH01B9.
           05  SALH-REC-TYPE        PIC X(2).
           05  SALH-SALVAGE-NO            PIC X(12).
           05  SALH-HULL-REF              PIC X(16).
           05  SALH-CARGO-CLASS           PIC X(4).
           05  SALH-COUNTRY-CODE          PIC X(2).
           05  SALH-DEDUCTIBLE-AMOUNT     PIC S9(11)V99 COMP-3.
           05  SALH-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  SALH-CREATED-BY            PIC X(12).
           05  SALH-SURVEYOR-REF          PIC X(12).
           05  SALH-LIEN-FLAG             PIC X.
           05  SALH-TREATY-REF            PIC X(12).
           05  SALH-FILLER          PIC X(37).
