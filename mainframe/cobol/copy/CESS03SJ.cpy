      * ==================================================================
      * COPYBOOK : CESS03SJ - GULF STORAGE CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESS03SJ.
           05  CESS-REC-TYPE        PIC X(2).
           05  CESS-CESSION-NO            PIC X(12).
           05  CESS-STORAGE-REF           PIC X(12).
           05  CESS-EXPIRY-DATE           PIC 9(8).
           05  CESS-EXPIRY-DATE-R REDEFINES CESS-EXPIRY-DATE.
               10  CESS-YYYY  PIC 9(4).
               10  CESS-MM    PIC 99.
               10  CESS-DD    PIC 99.
           05  CESS-CREATED-TS            PIC X(26).
           05  CESS-BROKER-REF            PIC X(14).
           05  CESS-LINE-COUNT            PIC S9(9) COMP.
           05  CESS-EFFECTIVE-DATE        PIC 9(8).
           05  CESS-EFFECTIVE-DATE-R REDEFINES CESS-EFFECTIVE-DATE.
               10  CESS-YYYY  PIC 9(4).
               10  CESS-MM    PIC 99.
               10  CESS-DD    PIC 99.
           05  CESS-LIEN-FLAG             PIC X.
           05  CESS-INSURED-NAME          PIC X(60).
           05  CESS-PORT-OF-LOADING       PIC X(5).
           05  CESS-REMARKS               PIC X(120).
           05  CESS-SURVEYOR-REF          PIC X(12).
           05  CESS-PRIORITY              PIC S9(9) COMP.
           05  CESS-FILLER          PIC X(35).
