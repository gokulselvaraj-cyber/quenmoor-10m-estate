      * ==================================================================
      * COPYBOOK : MANP06YB - NORDIC1PROJECT MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANP06YB.
           05  MANP-REC-TYPE        PIC X(2).
           05  MANP-MANIFEST-NO           PIC X(12).
           05  MANP-PROJECT-REF           PIC X(10).
           05  MANP-UPDATED-TS            PIC X(26).
           05  MANP-REMARKS               PIC X(120).
           05  MANP-QUANTITY              PIC S9(9) COMP.
           05  MANP-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  MANP-SURVEYOR-REF          PIC X(12).
           05  MANP-BROKER-REF            PIC X(14).
           05  MANP-CANCELLED-FLAG        PIC X.
           05  MANP-COUNTRY-CODE          PIC X(2).
           05  MANP-STATUS-CODE           PIC X(3).
           05  MANP-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  MANP-CREATED-TS            PIC X(26).
           05  MANP-FILLER          PIC X(27).
