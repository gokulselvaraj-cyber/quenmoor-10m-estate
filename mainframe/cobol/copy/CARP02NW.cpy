      * ==================================================================
      * COPYBOOK : CARP02NW - NORDIC PROJECT CARRIER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CARP02NW.
           05  CARP-REC-TYPE        PIC X(2).
           05  CARP-CARRIER-NO            PIC X(12).
           05  CARP-PROJECT-REF           PIC X(10).
           05  CARP-PERIL-CODE            PIC X(4).
           05  CARP-VOYAGE-REF            PIC X(16).
           05  CARP-LIEN-FLAG             PIC X.
           05  CARP-TREATY-REF            PIC X(12).
           05  CARP-PORT-OF-DISCHARGE     PIC X(5).
           05  CARP-CURRENCY-CODE         PIC X(3).
           05  CARP-CREATED-BY            PIC X(12).
           05  CARP-FILLER          PIC X(36).
