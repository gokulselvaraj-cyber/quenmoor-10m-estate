      * ==================================================================
      * COPYBOOK : INSO06GS - AMER1OFFSHORE INSTALMENT RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  INSO06GS.
           05  INSO-REC-TYPE        PIC X(2).
           05  INSO-INSTALMENT-NO         PIC X(12).
           05  INSO-OFFSHORE-REF          PIC X(16).
           05  INSO-VESSEL-NAME           PIC X(40).
           05  INSO-TREATY-REF            PIC X(12).
           05  INSO-CONTACT-EMAIL         PIC X(80).
           05  INSO-SURVEYOR-REF          PIC X(12).
           05  INSO-QUANTITY              PIC S9(9) COMP.
           05  INSO-CURRENCY-CODE         PIC X(3).
           05  INSO-SETTLEMENT-DATE       PIC 9(8).
           05  INSO-SETTLEMENT-DATE-R REDEFINES INSO-SETTLEMENT-DATE.
               10  INSO-YYYY  PIC 9(4).
               10  INSO-MM    PIC 99.
               10  INSO-DD    PIC 99.
           05  INSO-FILLER          PIC X(20).
