      * ==================================================================
      * COPYBOOK : BORH01UX - AMER HULL BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORH01UX.
           05  BORH-REC-TYPE        PIC X(2).
           05  BORH-BORDEREAU-NO          PIC X(12).
           05  BORH-HULL-REF              PIC X(12).
           05  BORH-EFFECTIVE-DATE        PIC 9(8).
           05  BORH-EFFECTIVE-DATE-R REDEFINES BORH-EFFECTIVE-DATE.
               10  BORH-YYYY  PIC 9(4).
               10  BORH-MM    PIC 99.
               10  BORH-DD    PIC 99.
           05  BORH-CURRENCY-CODE         PIC X(3).
           05  BORH-UPDATED-TS            PIC X(26).
           05  BORH-CONTACT-EMAIL         PIC X(80).
           05  BORH-CREATED-TS            PIC X(26).
           05  BORH-SURVEYOR-REF          PIC X(12).
           05  BORH-GROSS-AMOUNT          PIC S9(11)V99 COMP-3.
           05  BORH-INSURED-NAME          PIC X(60).
           05  BORH-PORT-OF-LOADING       PIC X(5).
           05  BORH-VOYAGE-REF            PIC X(16).
           05  BORH-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BORH-FILLER          PIC X(25).
