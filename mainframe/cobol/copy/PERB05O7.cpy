      * ==================================================================
      * COPYBOOK : PERB05O7 - APAC1BROKER PERIL RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  PERB05O7.
           05  PERB-REC-TYPE        PIC X(2).
           05  PERB-PERIL-NO              PIC X(12).
           05  PERB-BROKER-REF            PIC X(10).
           05  PERB-STATUS-CODE           PIC X(3).
           05  PERB-EFFECTIVE-DATE        PIC 9(8).
           05  PERB-EFFECTIVE-DATE-R REDEFINES PERB-EFFECTIVE-DATE.
               10  PERB-YYYY  PIC 9(4).
               10  PERB-MM    PIC 99.
               10  PERB-DD    PIC 99.
           05  PERB-TREATY-REF            PIC X(12).
           05  PERB-PORT-OF-DISCHARGE     PIC X(5).
           05  PERB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  PERB-CURRENCY-CODE         PIC X(3).
           05  PERB-CONTACT-EMAIL         PIC X(80).
           05  PERB-LINE-COUNT            PIC S9(9) COMP.
           05  PERB-CANCELLED-FLAG        PIC X.
           05  PERB-COUNTRY-CODE          PIC X(2).
           05  PERB-FILLER          PIC X(23).
