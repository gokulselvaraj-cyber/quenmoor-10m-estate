      * ==================================================================
      * COPYBOOK : CERS01WZ - AMER STORAGE CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERS01WZ.
           05  CERS-REC-TYPE        PIC X(2).
           05  CERS-CERTIFICATE-NO        PIC X(12).
           05  CERS-STORAGE-REF           PIC X(16).
           05  CERS-SURVEYOR-REF          PIC X(12).
           05  CERS-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  CERS-CONTACT-EMAIL         PIC X(80).
           05  CERS-BROKER-REF            PIC X(14).
           05  CERS-PERIL-CODE            PIC X(4).
           05  CERS-COUNTRY-CODE          PIC X(2).
           05  CERS-CANCELLED-FLAG        PIC X.
           05  CERS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CERS-EFFECTIVE-DATE        PIC 9(8).
           05  CERS-EFFECTIVE-DATE-R REDEFINES CERS-EFFECTIVE-DATE.
               10  CERS-YYYY  PIC 9(4).
               10  CERS-MM    PIC 99.
               10  CERS-DD    PIC 99.
           05  CERS-FILLER          PIC X(27).
