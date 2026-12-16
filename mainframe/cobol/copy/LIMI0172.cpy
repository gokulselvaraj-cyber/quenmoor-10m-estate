      * ==================================================================
      * COPYBOOK : LIMI0172 - APAC INLAND LIMIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  LIMI0172.
           05  LIMI-REC-TYPE        PIC X(2).
           05  LIMI-LIMIT-NO              PIC X(12).
           05  LIMI-INLAND-REF            PIC X(10).
           05  LIMI-CURRENCY-CODE         PIC X(3).
           05  LIMI-SURVEYOR-REF          PIC X(12).
           05  LIMI-COUNTRY-CODE          PIC X(2).
           05  LIMI-BROKER-REF            PIC X(14).
           05  LIMI-VESSEL-NAME           PIC X(40).
           05  LIMI-EFFECTIVE-DATE        PIC 9(8).
           05  LIMI-EFFECTIVE-DATE-R REDEFINES LIMI-EFFECTIVE-DATE.
               10  LIMI-YYYY  PIC 9(4).
               10  LIMI-MM    PIC 99.
               10  LIMI-DD    PIC 99.
           05  LIMI-REMARKS               PIC X(120).
           05  LIMI-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  LIMI-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  LIMI-RATE-PCT              PIC S9(11)V99 COMP-3.
           05  LIMI-FILLER          PIC X(30).
