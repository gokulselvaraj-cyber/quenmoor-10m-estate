      * ==================================================================
      * COPYBOOK : LIMO07OE - IBERIA1OFFSHORE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMO07OE.
           05  LIMO-REC-TYPE        PIC X(2).
           05  LIMO-LIMIT-NO              PIC X(12).
           05  LIMO-OFFSHORE-REF          PIC X(10).
           05  LIMO-COUNTRY-CODE          PIC X(2).
           05  LIMO-APPROVED-FLAG         PIC X.
           05  LIMO-UPDATED-TS            PIC X(26).
           05  LIMO-CONTACT-EMAIL         PIC X(80).
           05  LIMO-CREATED-TS            PIC X(26).
           05  LIMO-LIEN-FLAG             PIC X.
           05  LIMO-PORT-OF-DISCHARGE     PIC X(5).
           05  LIMO-VESSEL-NAME           PIC X(40).
           05  LIMO-TREATY-REF            PIC X(12).
           05  LIMO-FILLER          PIC X(30).
