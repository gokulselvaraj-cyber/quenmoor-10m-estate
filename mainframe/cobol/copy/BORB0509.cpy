      * ==================================================================
      * COPYBOOK : BORB0509 - EMEA1BROKER BORDEREAU RECORD
      * LENGTH   : FIXED, SEE LAYOUT BELOW (EBCDIC)
      * ==================================================================
       01  BORB0509.
           05  BORB-REC-TYPE        PIC X(2).
           05  BORB-BORDEREAU-NO          PIC X(12).
           05  BORB-BROKER-REF            PIC X(12).
           05  BORB-EXPIRY-DATE           PIC 9(8).
           05  BORB-EXPIRY-DATE-R REDEFINES BORB-EXPIRY-DATE.
               10  BORB-YYYY  PIC 9(4).
               10  BORB-MM    PIC 99.
               10  BORB-DD    PIC 99.
           05  BORB-COUNTRY-CODE          PIC X(2).
           05  BORB-GROSS-WEIGHT-KG       PIC S9(11)V99 COMP-3.
           05  BORB-SETTLEMENT-DATE       PIC 9(8).
           05  BORB-SETTLEMENT-DATE-R REDEFINES BORB-SETTLEMENT-DATE.
               10  BORB-YYYY  PIC 9(4).
               10  BORB-MM    PIC 99.
               10  BORB-DD    PIC 99.
           05  BORB-TREATY-REF            PIC X(12).
           05  BORB-TAX-AMOUNT            PIC S9(11)V99 COMP-3.
           05  BORB-SUM-INSURED           PIC S9(11)V99 COMP-3.
           05  BORB-PERIL-CODE            PIC X(4).
           05  BORB-STATUS-CODE           PIC X(3).
           05  BORB-SURVEYOR-REF          PIC X(12).
           05  BORB-PORT-OF-DISCHARGE     PIC X(5).
           05  BORB-FILLER          PIC X(25).
