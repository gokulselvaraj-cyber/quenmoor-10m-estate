      * ==================================================================
      * COPYBOOK : CARI03OK - GULF INLAND CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARI03OK.
           05  CARI-REC-TYPE        PIC X(2).
           05  CARI-CARRIER-NO            PIC X(12).
           05  CARI-INLAND-REF            PIC X(10).
           05  CARI-CREATED-TS            PIC X(26).
           05  CARI-CREATED-BY            PIC X(12).
           05  CARI-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CARI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  CARI-TREATY-REF            PIC X(12).
           05  CARI-EFFECTIVE-DATE        PIC 9(8).
           05  CARI-EFFECTIVE-DATE-R REDEFINES CARI-EFFECTIVE-DATE.
               10  CARI-YYYY  PIC 9(4).
               10  CARI-MM    PIC 99.
               10  CARI-DD    PIC 99.
           05  CARI-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CARI-APPROVED-FLAG         PIC X.
           05  CARI-INSURED-NAME          PIC X(60).
           05  CARI-LIEN-FLAG             PIC X.
           05  CARI-FILLER          PIC X(36).
