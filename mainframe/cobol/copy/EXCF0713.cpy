      * ==================================================================
      * COPYBOOK : EXCF0713 - NORDIC1FLEET EXCESS RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  EXCF0713.
           05  EXCF-REC-TYPE        PIC X(2).
           05  EXCF-EXCESS-NO             PIC X(12).
           05  EXCF-FLEET-REF             PIC X(10).
           05  EXCF-LIEN-FLAG             PIC X.
           05  EXCF-REMARKS               PIC X(120).
           05  EXCF-COUNTRY-CODE          PIC X(2).
           05  EXCF-VESSEL-NAME           PIC X(40).
           05  EXCF-CARGO-CLASS           PIC X(4).
           05  EXCF-EFFECTIVE-DATE        PIC 9(8).
           05  EXCF-EFFECTIVE-DATE-R REDEFINES EXCF-EFFECTIVE-DATE.
               10  EXCF-YYYY  PIC 9(4).
               10  EXCF-MM    PIC 99.
               10  EXCF-DD    PIC 99.
           05  EXCF-CONTACT-EMAIL         PIC X(80).
           05  EXCF-TREATY-REF            PIC X(12).
           05  EXCF-STATUS-CODE           PIC X(3).
           05  EXCF-QUANTITY              PIC S9(9) COMP.
           05  EXCF-FILLER          PIC X(31).
