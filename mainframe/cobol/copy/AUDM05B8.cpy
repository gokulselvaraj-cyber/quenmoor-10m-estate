      * ==================================================================
      * COPYBOOK : AUDM05B8 - EMEA1MARINE AUDIT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  AUDM05B8.
           05  AUDM-REC-TYPE        PIC X(2).
           05  AUDM-AUDIT-NO              PIC X(12).
           05  AUDM-MARINE-REF            PIC X(10).
           05  AUDM-BROKER-REF            PIC X(14).
           05  AUDM-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  AUDM-NET-AMOUNT            PIC S9(11)V99 COMP-3.
           05  AUDM-CONTACT-EMAIL         PIC X(80).
           05  AUDM-EXPIRY-DATE           PIC 9(8).
           05  AUDM-EXPIRY-DATE-R REDEFINES AUDM-EXPIRY-DATE.
               10  AUDM-YYYY  PIC 9(4).
               10  AUDM-MM    PIC 99.
               10  AUDM-DD    PIC 99.
           05  AUDM-COUNTRY-CODE          PIC X(2).
           05  AUDM-CURRENCY-CODE         PIC X(3).
           05  AUDM-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  AUDM-FILLER          PIC X(36).
