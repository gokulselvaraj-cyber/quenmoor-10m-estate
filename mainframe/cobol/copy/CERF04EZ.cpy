      * ==================================================================
      * COPYBOOK : CERF04EZ - BALTIC FLEET CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERF04EZ.
           05  CERF-REC-TYPE        PIC X(2).
           05  CERF-CERTIFICATE-NO        PIC X(12).
           05  CERF-FLEET-REF             PIC X(16).
           05  CERF-COUNTRY-CODE          PIC X(2).
           05  CERF-PORT-OF-LOADING       PIC X(5).
           05  CERF-EFFECTIVE-DATE        PIC 9(8).
           05  CERF-EFFECTIVE-DATE-R REDEFINES CERF-EFFECTIVE-DATE.
               10  CERF-YYYY  PIC 9(4).
               10  CERF-MM    PIC 99.
               10  CERF-DD    PIC 99.
           05  CERF-APPROVED-FLAG         PIC X.
           05  CERF-CONTACT-EMAIL         PIC X(80).
           05  CERF-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  CERF-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CERF-SURVEYOR-REF          PIC X(12).
           05  CERF-QUANTITY              PIC S9(9) COMP.
           05  CERF-SETTLEMENT-DATE       PIC 9(8).
           05  CERF-SETTLEMENT-DATE-R REDEFINES CERF-SETTLEMENT-DATE.
               10  CERF-YYYY  PIC 9(4).
               10  CERF-MM    PIC 99.
               10  CERF-DD    PIC 99.
           05  CERF-TREATY-REF            PIC X(12).
           05  CERF-FILLER          PIC X(27).
