      * ==================================================================
      * COPYBOOK : LIMO010E - EMEA OFFSHORE LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMO010E.
           05  LIMO-REC-TYPE        PIC X(2).
           05  LIMO-LIMIT-NO              PIC X(12).
           05  LIMO-OFFSHORE-REF          PIC X(12).
           05  LIMO-PERIL-CODE            PIC X(4).
           05  LIMO-STATUS-CODE           PIC X(3).
           05  LIMO-PORT-OF-LOADING       PIC X(5).
           05  LIMO-CREATED-BY            PIC X(12).
           05  LIMO-CREATED-TS            PIC X(26).
           05  LIMO-VESSEL-NAME           PIC X(40).
           05  LIMO-SURVEYOR-REF          PIC X(12).
           05  LIMO-CONTACT-EMAIL         PIC X(80).
           05  LIMO-QUANTITY              PIC S9(9) COMP.
           05  LIMO-FILLER          PIC X(30).
