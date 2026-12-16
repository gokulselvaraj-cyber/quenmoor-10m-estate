      * ==================================================================
      * COPYBOOK : JOUL03JE - GULF LIABILITY JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUL03JE.
           05  JOUL-REC-TYPE        PIC X(2).
           05  JOUL-JOURNAL-NO            PIC X(12).
           05  JOUL-LIABILITY-REF         PIC X(10).
           05  JOUL-CURRENCY-CODE         PIC X(3).
           05  JOUL-VESSEL-NAME           PIC X(40).
           05  JOUL-CREATED-TS            PIC X(26).
           05  JOUL-PORT-OF-DISCHARGE     PIC X(5).
           05  JOUL-COUNTRY-CODE          PIC X(2).
           05  JOUL-PERIL-CODE            PIC X(4).
           05  JOUL-CONTACT-EMAIL         PIC X(80).
           05  JOUL-QUANTITY              PIC S9(9) COMP.
           05  JOUL-FILLER          PIC X(18).
