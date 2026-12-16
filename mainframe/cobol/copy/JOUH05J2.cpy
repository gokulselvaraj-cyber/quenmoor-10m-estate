      * ==================================================================
      * COPYBOOK : JOUH05J2 - EMEA1HULL JOURNAL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  JOUH05J2.
           05  JOUH-REC-TYPE        PIC X(2).
           05  JOUH-JOURNAL-NO            PIC X(12).
           05  JOUH-HULL-REF              PIC X(12).
           05  JOUH-SURVEYOR-REF          PIC X(12).
           05  JOUH-QUANTITY              PIC S9(9) COMP.
           05  JOUH-PORT-OF-DISCHARGE     PIC X(5).
           05  JOUH-EXPIRY-DATE           PIC 9(8).
           05  JOUH-EXPIRY-DATE-R REDEFINES JOUH-EXPIRY-DATE.
               10  JOUH-YYYY  PIC 9(4).
               10  JOUH-MM    PIC 99.
               10  JOUH-DD    PIC 99.
           05  JOUH-VESSEL-NAME           PIC X(40).
           05  JOUH-VOYAGE-REF            PIC X(16).
           05  JOUH-CONTACT-EMAIL         PIC X(80).
           05  JOUH-FILLER          PIC X(30).
