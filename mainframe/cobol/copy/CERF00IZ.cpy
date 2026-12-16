      * ==================================================================
      * COPYBOOK : CERF00IZ - FLEET CERTIFICATE RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  CERF00IZ.
           05  CERF-REC-TYPE        PIC X(2).
           05  CERF-CERTIFICATE-NO        PIC X(12).
           05  CERF-FLEET-REF             PIC X(16).
           05  CERF-COUNTRY-CODE          PIC X(2).
           05  CERF-PORT-OF-LOADING       PIC X(5).
           05  CERF-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  CERF-UPDATED-TS            PIC X(26).
           05  CERF-INSURED-NAME          PIC X(60).
           05  CERF-CONTACT-EMAIL         PIC X(80).
           05  CERF-CURRENCY-CODE         PIC X(3).
           05  CERF-FILLER          PIC X(27).
