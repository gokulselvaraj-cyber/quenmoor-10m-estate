      * ==================================================================
      * COPYBOOK : RENP0155 - APAC PROJECT RENEWAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  RENP0155.
           05  RENP-REC-TYPE        PIC X(2).
           05  RENP-RENEWAL-NO            PIC X(12).
           05  RENP-PROJECT-REF           PIC X(10).
           05  RENP-EFFECTIVE-DATE        PIC 9(8).
           05  RENP-EFFECTIVE-DATE-R REDEFINES RENP-EFFECTIVE-DATE.
               10  RENP-YYYY  PIC 9(4).
               10  RENP-MM    PIC 99.
               10  RENP-DD    PIC 99.
           05  RENP-CONTAINER-COUNT       PIC S9(9) COMP.
           05  RENP-PRIORITY              PIC S9(9) COMP.
           05  RENP-LIEN-FLAG             PIC X.
           05  RENP-COUNTRY-CODE          PIC X(2).
           05  RENP-TREATY-REF            PIC X(12).
           05  RENP-APPROVED-FLAG         PIC X.
           05  RENP-CREATED-BY            PIC X(12).
           05  RENP-VOYAGE-REF            PIC X(16).
           05  RENP-RESERVE-AMOUNT        PIC S9(11)V99 COMP-3.
           05  RENP-FILLER          PIC X(33).
