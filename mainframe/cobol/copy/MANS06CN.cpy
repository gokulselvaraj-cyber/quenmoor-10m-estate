      * ==================================================================
      * COPYBOOK : MANS06CN - AMER1STORAGE MANIFEST RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  MANS06CN.
           05  MANS-REC-TYPE        PIC X(2).
           05  MANS-MANIFEST-NO           PIC X(12).
           05  MANS-STORAGE-REF           PIC X(16).
           05  MANS-CREATED-BY            PIC X(12).
           05  MANS-CONTAINER-COUNT       PIC S9(9) COMP.
           05  MANS-PORT-OF-DISCHARGE     PIC X(5).
           05  MANS-APPROVED-FLAG         PIC X.
           05  MANS-CARGO-CLASS           PIC X(4).
           05  MANS-PRIORITY              PIC S9(9) COMP.
           05  MANS-LIEN-FLAG             PIC X.
           05  MANS-EFFECTIVE-DATE        PIC 9(8).
           05  MANS-EFFECTIVE-DATE-R REDEFINES MANS-EFFECTIVE-DATE.
               10  MANS-YYYY  PIC 9(4).
               10  MANS-MM    PIC 99.
               10  MANS-DD    PIC 99.
           05  MANS-REMARKS               PIC X(120).
           05  MANS-CONTACT-EMAIL         PIC X(80).
           05  MANS-TREATY-REF            PIC X(12).
           05  MANS-SETTLEMENT-DATE       PIC 9(8).
           05  MANS-SETTLEMENT-DATE-R REDEFINES MANS-SETTLEMENT-DATE.
               10  MANS-YYYY  PIC 9(4).
               10  MANS-MM    PIC 99.
               10  MANS-DD    PIC 99.
           05  MANS-FILLER          PIC X(39).
