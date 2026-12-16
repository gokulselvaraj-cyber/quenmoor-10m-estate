      * ==================================================================
      * COPYBOOK : WARO001B - OFFSHORE WARRANTY RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  WARO001B.
           05  WARO-REC-TYPE        PIC X(2).
           05  WARO-WARRANTY-NO           PIC X(12).
           05  WARO-OFFSHORE-REF          PIC X(10).
           05  WARO-PORT-OF-LOADING       PIC X(5).
           05  WARO-LIEN-FLAG             PIC X.
           05  WARO-REMARKS               PIC X(120).
           05  WARO-VOYAGE-REF            PIC X(16).
           05  WARO-CONTACT-EMAIL         PIC X(80).
           05  WARO-COUNTRY-CODE          PIC X(2).
           05  WARO-EXPIRY-DATE           PIC 9(8).
           05  WARO-EXPIRY-DATE-R REDEFINES WARO-EXPIRY-DATE.
               10  WARO-YYYY  PIC 9(4).
               10  WARO-MM    PIC 99.
               10  WARO-DD    PIC 99.
           05  WARO-STATUS-CODE           PIC X(3).
           05  WARO-CONTAINER-COUNT       PIC S9(9) COMP.
           05  WARO-FILLER          PIC X(39).
