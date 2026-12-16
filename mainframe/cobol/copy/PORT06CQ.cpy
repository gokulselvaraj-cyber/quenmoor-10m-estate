      * ==================================================================
      * COPYBOOK : PORT06CQ - AMER1TRANSIT PORT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PORT06CQ.
           05  PORT-REC-TYPE        PIC X(2).
           05  PORT-PORT-NO               PIC X(12).
           05  PORT-TRANSIT-REF           PIC X(16).
           05  PORT-PORT-OF-LOADING       PIC X(5).
           05  PORT-TREATY-REF            PIC X(12).
           05  PORT-BROKER-REF            PIC X(14).
           05  PORT-PORT-OF-DISCHARGE     PIC X(5).
           05  PORT-SURVEYOR-REF          PIC X(12).
           05  PORT-REMARKS               PIC X(120).
           05  PORT-CREATED-BY            PIC X(12).
           05  PORT-EXPIRY-DATE           PIC 9(8).
           05  PORT-EXPIRY-DATE-R REDEFINES PORT-EXPIRY-DATE.
               10  PORT-YYYY  PIC 9(4).
               10  PORT-MM    PIC 99.
               10  PORT-DD    PIC 99.
           05  PORT-VOYAGE-REF            PIC X(16).
           05  PORT-QUANTITY              PIC S9(9) COMP.
           05  PORT-FILLER          PIC X(18).
