      * ==================================================================
      * COPYBOOK : LIMO06KE - AMER1OFFSHORE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMO06KE.
           05  LIMO-REC-TYPE        PIC X(2).
           05  LIMO-LIMIT-NO              PIC X(12).
           05  LIMO-OFFSHORE-REF          PIC X(12).
           05  LIMO-UPDATED-TS            PIC X(26).
           05  LIMO-PORT-OF-DISCHARGE     PIC X(5).
           05  LIMO-PORT-OF-LOADING       PIC X(5).
           05  LIMO-LIEN-FLAG             PIC X.
           05  LIMO-REMARKS               PIC X(120).
           05  LIMO-CONTACT-EMAIL         PIC X(80).
           05  LIMO-CURRENCY-CODE         PIC X(3).
           05  LIMO-FILLER          PIC X(30).
