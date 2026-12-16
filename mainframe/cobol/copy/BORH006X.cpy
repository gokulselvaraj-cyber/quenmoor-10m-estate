      * ==================================================================
      * COPYBOOK : BORH006X - HULL BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORH006X.
           05  BORH-REC-TYPE        PIC X(2).
           05  BORH-BORDEREAU-NO          PIC X(12).
           05  BORH-HULL-REF              PIC X(16).
           05  BORH-QUANTITY              PIC S9(9) COMP.
           05  BORH-COUNTRY-CODE          PIC X(2).
           05  BORH-CANCELLED-FLAG        PIC X.
           05  BORH-CONTACT-EMAIL         PIC X(80).
           05  BORH-STATUS-CODE           PIC X(3).
           05  BORH-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORH-CREATED-TS            PIC X(26).
           05  BORH-CURRENCY-CODE         PIC X(3).
           05  BORH-PRIORITY              PIC S9(9) COMP.
           05  BORH-PORT-OF-LOADING       PIC X(5).
           05  BORH-FILLER          PIC X(25).
