      * ==================================================================
      * COPYBOOK : CARI06GK - AMER1INLAND CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARI06GK.
           05  CARI-REC-TYPE        PIC X(2).
           05  CARI-CARRIER-NO            PIC X(12).
           05  CARI-INLAND-REF            PIC X(16).
           05  CARI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  CARI-QUANTITY              PIC S9(9) COMP.
           05  CARI-EFFECTIVE-DATE        PIC 9(8).
           05  CARI-EFFECTIVE-DATE-R REDEFINES CARI-EFFECTIVE-DATE.
               10  CARI-YYYY  PIC 9(4).
               10  CARI-MM    PIC 99.
               10  CARI-DD    PIC 99.
           05  CARI-BROKER-REF            PIC X(14).
           05  CARI-CANCELLED-FLAG        PIC X.
           05  CARI-LIEN-FLAG             PIC X.
           05  CARI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  CARI-STATUS-CODE           PIC X(3).
           05  CARI-TREATY-REF            PIC X(12).
           05  CARI-PORT-OF-DISCHARGE     PIC X(5).
           05  CARI-CONTACT-EMAIL         PIC X(80).
           05  CARI-APPROVED-FLAG         PIC X.
           05  CARI-FILLER          PIC X(36).
