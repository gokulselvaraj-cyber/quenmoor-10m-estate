      * ==================================================================
      * COPYBOOK : CESH03NJ - GULF HULL CESSION RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CESH03NJ.
           05  CESH-REC-TYPE        PIC X(2).
           05  CESH-CESSION-NO            PIC X(12).
           05  CESH-HULL-REF              PIC X(10).
           05  CESH-EXPIRY-DATE           PIC 9(8).
           05  CESH-EXPIRY-DATE-R REDEFINES CESH-EXPIRY-DATE.
               10  CESH-YYYY  PIC 9(4).
               10  CESH-MM    PIC 99.
               10  CESH-DD    PIC 99.
           05  CESH-CONTACT-EMAIL         PIC X(80).
           05  CESH-VOYAGE-REF            PIC X(16).
           05  CESH-TREATY-REF            PIC X(12).
           05  CESH-LIEN-FLAG             PIC X.
           05  CESH-CREATED-TS            PIC X(26).
           05  CESH-VESSEL-NAME           PIC X(40).
           05  CESH-CONTAINER-COUNT       PIC S9(9) COMP.
           05  CESH-QUANTITY              PIC S9(9) COMP.
           05  CESH-FILLER          PIC X(23).
