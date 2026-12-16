      * ==================================================================
      * COPYBOOK : ADJI07AQ - IBERIA1INLAND ADJUSTER RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  ADJI07AQ.
           05  ADJI-REC-TYPE        PIC X(2).
           05  ADJI-ADJUSTER-NO           PIC X(12).
           05  ADJI-INLAND-REF            PIC X(10).
           05  ADJI-EFFECTIVE-DATE        PIC 9(8).
           05  ADJI-EFFECTIVE-DATE-R REDEFINES ADJI-EFFECTIVE-DATE.
               10  ADJI-YYYY  PIC 9(4).
               10  ADJI-MM    PIC 99.
               10  ADJI-DD    PIC 99.
           05  ADJI-BROKER-REF            PIC X(14).
           05  ADJI-CONTACT-EMAIL         PIC X(80).
           05  ADJI-STATUS-CODE           PIC X(3).
           05  ADJI-COUNTRY-CODE          PIC X(2).
           05  ADJI-CREATED-BY            PIC X(12).
           05  ADJI-CURRENCY-CODE         PIC X(3).
           05  ADJI-LINE-COUNT            PIC S9(9) COMP.
           05  ADJI-UPDATED-TS            PIC X(26).
           05  ADJI-VESSEL-NAME           PIC X(40).
           05  ADJI-EXPIRY-DATE           PIC 9(8).
           05  ADJI-EXPIRY-DATE-R REDEFINES ADJI-EXPIRY-DATE.
               10  ADJI-YYYY  PIC 9(4).
               10  ADJI-MM    PIC 99.
               10  ADJI-DD    PIC 99.
           05  ADJI-FILLER          PIC X(18).
